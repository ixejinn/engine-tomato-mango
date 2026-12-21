#ifndef MANGO_NETWORKEVENTS_H
#define MANGO_NETWORKEVENTS_H

namespace tomato::Event
{
    struct NetworkModeRequest
    {
        bool client;
        bool server;
    };

    struct SetServerAddressRequest
    {
        std::string ip;
        uint16_t port;
    };

}

#endif //MANGO_NETWORKEVENTS_H
