#ifndef HOA_LINK_CABLE_H
#define HOA_LINK_CABLE_H

#include "bn_optional.h"
#include <cstdint>

namespace hoa
{

enum class LinkPacketType : uint8_t
{
    PING = 0x01,
    HERO_SYNC = 0x02,
    COMBAT_ACTION = 0x03
};

struct LinkStatus
{
    bool connected = false;
    int player_count = 1;
    int local_player_id = 0;
    bn::optional<int> last_received_data;
};

class LinkCable
{
public:
    static void send_packet(LinkPacketType type, uint8_t payload);
    static LinkStatus poll();
};

} // namespace hoa

#endif
