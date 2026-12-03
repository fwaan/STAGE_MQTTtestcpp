#include "SensoreTemperatura.hpp"
#include "SensoreUmidita.hpp"

#include <boost/asio/detached.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/mqtt5/mqtt_client.hpp>
#include <boost/mqtt5/types.hpp>

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using client_type = boost::mqtt5::mqtt_client<boost::asio::ip::tcp::socket>;

void pubblica(
    client_type& client,
    Sensore& sensore,
    std::size_t& pubblicazioni_in_attesa
) {
    const std::string topic{sensore.topic()};
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(1) << sensore.leggi();
    const std::string payload = stream.str();

    std::cout << "Invio " << topic << ": " << payload << '\n';

    client.async_publish<boost::mqtt5::qos_e::at_most_once>(
        topic, payload,
        boost::mqtt5::retain_e::yes, boost::mqtt5::publish_props {},
        [&client, &pubblicazioni_in_attesa, topic](
            boost::mqtt5::error_code ec
        ) {
            if (ec) {
                std::cerr << "Errore pubblicazione su " << topic
                          << ": " << ec.message() << '\n';
            } else {
                std::cout << "Pubblicato su " << topic << '\n';
            }

            if (--pubblicazioni_in_attesa == 0) {
                client.async_disconnect(boost::asio::detached);
            }
        }
    );
}

} // namespace

int main() {
    boost::asio::io_context io_context;
    client_type client(io_context);

    SensoreTemperatura temperatura;
    SensoreUmidita umidita;
    std::size_t pubblicazioni_in_attesa = 2;

    client.brokers("127.0.0.1", 1883)
        .credentials("sensori-publisher")
        .async_run(boost::asio::detached);

    pubblica(client, temperatura, pubblicazioni_in_attesa);
    pubblica(client, umidita, pubblicazioni_in_attesa);

    io_context.run();
}
