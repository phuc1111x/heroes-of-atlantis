#include "link_cable.h"
#include "bn_link.h"
#include "bn_link_state.h"

namespace hoa
{

void LinkCable::send_packet(LinkPacketType type, uint8_t payload)
{
    // Pack 16-bit GBA SIO Multiplay word: high byte = packet type, low byte = payload
    int packet = (static_cast<int>(type) << 8) | static_cast<int>(payload);
    bn::link::send(packet);
}

LinkStatus LinkCable::poll()
{
    LinkStatus status;

    if(bn::optional<bn::link_state> state = bn::link::receive())
    {
        status.connected = state->player_count() > 1;
        status.player_count = state->player_count();
        status.local_player_id = state->current_player_id();

        if(!state->other_players().empty())
        {
            status.last_received_data = state->other_players().front().data();
        }
    }

    return status;
}

} // namespace hoa
