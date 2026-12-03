#include "Sensore.hpp"

#include <boost/asio/detached.hpp>
#include <boost/asio/error.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/signal_set.hpp>
#include <boost/mqtt5/mqtt_client.hpp>
#include <boost/mqtt5/reason_codes.hpp>
#include <boost/mqtt5/types.hpp>

#include <csignal>
#include <iostream>
#include <string>
#include <vector>

namespace {

using client_type = boost::mqtt5::mqtt_client<boost::asio::ip::tcp::socket>;

void ricevi_prossimo(client_type& client) {
    client.async_receive(
        [&client](
            boost::mqtt5::error_code ec,
            std::string topic,
            std::string payload,
            boost::mqtt5::publish_props
        ) {
            if (ec) {
                if (ec != boost::asio::error::operation_aborted) {
                    std::cerr << "Errore ricezione: " << ec.message() << '\n';
                }
                return;
            }

            std::cout << topic << " -> " << payload << std::endl;
            ricevi_prossimo(client);
        }
    );
}

} // namespace

int main() {
    boost::asio::io_context io_context;
    client_type client(io_context);

    client.brokers("127.0.0.1", 1883)
        .credentials("sensori-subscriber")
        .async_run(boost::asio::detached);

    std::vector<boost::mqtt5::subscribe_topic> topics{
        {std::string(mqtt_topics::temperatura), {}},
        {std::string(mqtt_topics::umidita), {}}
    };

    client.async_subscribe(
        topics, boost::mqtt5::subscribe_props {},
        [&client](
            boost::mqtt5::error_code ec,
            std::vector<boost::mqtt5::reason_code> codes,
            auto
        ) {
            if (ec) {
                std::cerr << "Errore sottoscrizione: " << ec.message() << '\n';
                client.cancel();
                return;
            }

            for (const auto& code : codes) {
                if (code) {
                    std::cerr << "Sottoscrizione rifiutata: "
                              << code.message() << '\n';
                    client.cancel();
                    return;
                }
            }

            std::cout << "In ascolto su temperatura e umidita. Ctrl+C per uscire.\n";
            ricevi_prossimo(client);
        }
    );

    boost::asio::signal_set signals(io_context, SIGINT);
    signals.async_wait([&client](boost::mqtt5::error_code ec, int) {
        if (!ec) {
            client.cancel();
        }
    });

    io_context.run();
}
