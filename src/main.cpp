#include "bn_core.h"
#include "bn_bg_palettes.h"
#include "bn_color.h"
#include "bn_keypad.h"
#include "bn_random.h"
#include "bn_sprite_ptr.h"
#include "bn_sprite_text_generator.h"
#include "bn_string.h"
#include "bn_vector.h"

#include "common_variable_8x16_sprite_font.h"
#include "game_types.h"
#include "link_cable.h"

namespace
{

enum class Scene : uint8_t
{
    TITLE,
    CLASS_SELECT,
    TOWN,
    DUNGEON,
    EQUIPMENT,
    LINK_ARENA
};

hoa::Hero create_starter_hero(hoa::HeroClass hc)
{
    hoa::Hero h;
    h.hero_class = hc;
    h.level = 1;
    h.xp = 0;
    h.gold = 50;

    switch(hc)
    {
        case hoa::HeroClass::WARRIOR:
            h.base_stats = {120, 14, 10, 8, 5};
            break;
        case hoa::HeroClass::MAGE:
            h.base_stats = {85, 18, 5, 10, 10};
            break;
        case hoa::HeroClass::ROGUE:
            h.base_stats = {95, 15, 7, 15, 20};
            break;
    }

    h.current_hp = h.base_stats.max_hp;

    // Starter weapon
    hoa::Item starter;
    starter.valid = true;
    starter.slot = hoa::ItemSlot::WEAPON;
    starter.rarity = hoa::Rarity::COMMON;
    starter.level = 1;
    starter.bonus = {0, 4, 0, 0, 2};
    h.equipment[static_cast<int>(hoa::ItemSlot::WEAPON)] = starter;

    return h;
}

hoa::Item roll_loot(bn::random& rng, uint8_t floor_level)
{
    hoa::Item item;
    item.valid = true;
    item.slot = static_cast<hoa::ItemSlot>(rng.get_int(static_cast<int>(hoa::ItemSlot::COUNT)));
    item.level = floor_level;

    int roll = rng.get_int(100);
    if(roll < 50)      item.rarity = hoa::Rarity::COMMON;
    else if(roll < 78) item.rarity = hoa::Rarity::UNCOMMON;
    else if(roll < 92) item.rarity = hoa::Rarity::RARE;
    else if(roll < 98) item.rarity = hoa::Rarity::EPIC;
    else               item.rarity = hoa::Rarity::LEGENDARY;

    int mult = static_cast<int>(item.rarity) + 1;
    item.bonus.max_hp = static_cast<int16_t>(rng.get_int(4, 12) * mult);
    item.bonus.atk    = static_cast<int16_t>(rng.get_int(2, 6) * mult);
    item.bonus.def    = static_cast<int16_t>(rng.get_int(1, 5) * mult);
    item.bonus.spd    = static_cast<int16_t>(rng.get_int(0, 3) * mult);
    item.bonus.crit   = static_cast<int16_t>(rng.get_int(0, 4) * mult);

    return item;
}

void draw_line(bn::sprite_text_generator& gen, bn::vector<bn::sprite_ptr, 64>& sprites,
               bn::fixed x, bn::fixed y, const bn::string_view& text)
{
    gen.generate(x, y, text, sprites);
}

} // namespace

int main()
{
    bn::core::init();
    bn::bg_palettes::set_transparent_color(bn::color(2, 4, 10)); // Deep Atlantis ocean blue

    bn::sprite_text_generator text_gen(common::variable_8x16_sprite_font);
    text_gen.set_center_alignment();

    bn::vector<bn::sprite_ptr, 64> text_sprites;
    bn::random rng;

    Scene scene = Scene::TITLE;
    int menu_cursor = 0;
    hoa::Hero hero = create_starter_hero(hoa::HeroClass::WARRIOR);

    // Dungeon state
    uint8_t dungeon_floor = 1;
    int16_t enemy_hp = 45;
    int16_t enemy_max_hp = 45;
    bn::string<48> combat_log("A Sea Goblin appears!");
    hoa::Item last_drop;

    while(true)
    {
        rng.update();
        text_sprites.clear();

        if(scene == Scene::TITLE)
        {
            text_gen.set_center_alignment();
            draw_line(text_gen, text_sprites, 0, -35, "HEROES OF ATLANTIS");
            draw_line(text_gen, text_sprites, 0, -10, "GBA Loot RPG Prototype");
            draw_line(text_gen, text_sprites, 0, 25, "Press A to Start");

            if(bn::keypad::a_pressed() || bn::keypad::start_pressed())
            {
                scene = Scene::CLASS_SELECT;
                menu_cursor = 0;
            }
        }
        else if(scene == Scene::CLASS_SELECT)
        {
            text_gen.set_center_alignment();
            draw_line(text_gen, text_sprites, 0, -55, "CHOOSE YOUR HERO");

            const char* classes[3] = {"Warrior (High HP/DEF)", "Mage (High ATK)", "Rogue (High SPD/CRIT)"};
            for(int i = 0; i < 3; ++i)
            {
                bn::string<40> line;
                line.append(i == menu_cursor ? "> " : "  ");
                line.append(classes[i]);
                draw_line(text_gen, text_sprites, 0, -20 + i * 20, line);
            }
            draw_line(text_gen, text_sprites, 0, 55, "A: Confirm");

            if(bn::keypad::up_pressed())   menu_cursor = (menu_cursor + 2) % 3;
            if(bn::keypad::down_pressed()) menu_cursor = (menu_cursor + 1) % 3;
            if(bn::keypad::a_pressed())
            {
                hero = create_starter_hero(static_cast<hoa::HeroClass>(menu_cursor));
                scene = Scene::TOWN;
                menu_cursor = 0;
            }
        }
        else if(scene == Scene::TOWN)
        {
            hoa::Stats st = hero.total_stats();
            text_gen.set_left_alignment();

            bn::string<48> header;
            header.append(hoa::class_name(hero.hero_class));
            header.append(" Lv");
            header.append(bn::to_string<4>(hero.level));
            header.append("  HP:");
            header.append(bn::to_string<4>(hero.current_hp));
            header.append("/");
            header.append(bn::to_string<4>(st.max_hp));
            draw_line(text_gen, text_sprites, -110, -65, header);

            bn::string<48> stat_line;
            stat_line.append("ATK:");
            stat_line.append(bn::to_string<4>(st.atk));
            stat_line.append(" DEF:");
            stat_line.append(bn::to_string<4>(st.def));
            stat_line.append(" G:");
            stat_line.append(bn::to_string<6>(hero.gold));
            draw_line(text_gen, text_sprites, -110, -48, stat_line);

            const char* opts[4] = {
                "Enter Dungeon",
                "Equipment & Build",
                "Rest at Inn (Free)",
                "Link Arena (PvP)"
            };
            for(int i = 0; i < 4; ++i)
            {
                bn::string<32> line;
                line.append(i == menu_cursor ? "> " : "  ");
                line.append(opts[i]);
                draw_line(text_gen, text_sprites, -90, -15 + i * 18, line);
            }

            if(bn::keypad::up_pressed())   menu_cursor = (menu_cursor + 3) % 4;
            if(bn::keypad::down_pressed()) menu_cursor = (menu_cursor + 1) % 4;
            if(bn::keypad::a_pressed())
            {
                if(menu_cursor == 0)
                {
                    dungeon_floor = hero.level;
                    enemy_max_hp = 35 + dungeon_floor * 15;
                    enemy_hp = enemy_max_hp;
                    combat_log = "A Sea Goblin appears!";
                    last_drop.valid = false;
                    scene = Scene::DUNGEON;
                }
                else if(menu_cursor == 1)
                {
                    scene = Scene::EQUIPMENT;
                    menu_cursor = 0;
                }
                else if(menu_cursor == 2)
                {
                    hero.current_hp = st.max_hp;
                }
                else if(menu_cursor == 3)
                {
                    scene = Scene::LINK_ARENA;
                }
            }
        }
        else if(scene == Scene::DUNGEON)
        {
            hoa::Stats st = hero.total_stats();
            text_gen.set_left_alignment();

            bn::string<40> title;
            title.append("ATLANTIS RUINS F");
            title.append(bn::to_string<3>(dungeon_floor));
            draw_line(text_gen, text_sprites, -110, -65, title);

            bn::string<40> hp_line;
            hp_line.append("Hero HP: ");
            hp_line.append(bn::to_string<4>(hero.current_hp));
            hp_line.append("  Foe HP: ");
            hp_line.append(bn::to_string<4>(enemy_hp));
            draw_line(text_gen, text_sprites, -110, -40, hp_line);

            draw_line(text_gen, text_sprites, -110, -10, combat_log);

            if(enemy_hp > 0 && hero.current_hp > 0)
            {
                draw_line(text_gen, text_sprites, -110, 35, "A: Attack   B: Flee");

                if(bn::keypad::a_pressed())
                {
                    int dmg = st.atk + rng.get_int(0, 5);
                    if(rng.get_int(100) < st.crit) dmg *= 2;
                    enemy_hp -= static_cast<int16_t>(dmg);
                    if(enemy_hp < 0) enemy_hp = 0;

                    if(enemy_hp == 0)
                    {
                        uint32_t g = 15 + dungeon_floor * 10;
                        hero.gold += g;
                        hero.xp += 25;
                        if(hero.xp >= hero.level * 50)
                        {
                            hero.xp = 0;
                            hero.level++;
                            hero.base_stats.max_hp += 15;
                            hero.base_stats.atk += 3;
                            hero.base_stats.def += 2;
                            hero.current_hp = hero.total_stats().max_hp;
                        }
                        last_drop = roll_loot(rng, dungeon_floor);
                        // Auto-equip if slot empty or higher ATK+DEF
                        int s_idx = static_cast<int>(last_drop.slot);
                        const hoa::Item& cur = hero.equipment[s_idx];
                        if(!cur.valid || (last_drop.bonus.atk + last_drop.bonus.def > cur.bonus.atk + cur.bonus.def))
                        {
                            hero.equipment[s_idx] = last_drop;
                            combat_log = "Victory! Equipped new gear!";
                        }
                        else
                        {
                            combat_log = "Victory! Gained Gold & XP!";
                        }
                    }
                    else
                    {
                        int edmg = (8 + dungeon_floor * 4) - (st.def / 2);
                        if(edmg < 1) edmg = 1;
                        hero.current_hp -= static_cast<int16_t>(edmg);
                        if(hero.current_hp <= 0)
                        {
                            hero.current_hp = 1;
                            combat_log = "Defeated! Returned to Town.";
                            scene = Scene::TOWN;
                            menu_cursor = 0;
                        }
                        else
                        {
                            combat_log = "Hit foe! Foe strikes back!";
                        }
                    }
                }
                else if(bn::keypad::b_pressed())
                {
                    scene = Scene::TOWN;
                    menu_cursor = 0;
                }
            }
            else
            {
                if(last_drop.valid)
                {
                    bn::string<48> drop_str;
                    drop_str.append(hoa::rarity_name(last_drop.rarity));
                    drop_str.append(" ");
                    drop_str.append(hoa::slot_name(last_drop.slot));
                    drop_str.append(" +");
                    drop_str.append(bn::to_string<3>(last_drop.bonus.atk));
                    drop_str.append("ATK");
                    draw_line(text_gen, text_sprites, -110, 12, drop_str);
                }
                draw_line(text_gen, text_sprites, -110, 45, "A: Next Foe   B: Town");
                if(bn::keypad::a_pressed())
                {
                    dungeon_floor++;
                    enemy_max_hp = 35 + dungeon_floor * 15;
                    enemy_hp = enemy_max_hp;
                    combat_log = "A Deep Guardian appears!";
                    last_drop.valid = false;
                }
                else if(bn::keypad::b_pressed())
                {
                    scene = Scene::TOWN;
                    menu_cursor = 0;
                }
            }
        }
        else if(scene == Scene::EQUIPMENT)
        {
            text_gen.set_left_alignment();
            draw_line(text_gen, text_sprites, -110, -65, "EQUIPMENT & BUILD");

            for(int i = 0; i < static_cast<int>(hoa::ItemSlot::COUNT); ++i)
            {
                const hoa::Item& it = hero.equipment[i];
                bn::string<48> line;
                line.append(hoa::slot_name(static_cast<hoa::ItemSlot>(i)));
                line.append(": ");
                if(it.valid)
                {
                    line.append(hoa::rarity_name(it.rarity));
                    line.append(" +");
                    line.append(bn::to_string<3>(it.bonus.atk));
                    line.append("A/+");
                    line.append(bn::to_string<3>(it.bonus.def));
                    line.append("D");
                }
                else
                {
                    line.append("(Empty)");
                }
                draw_line(text_gen, text_sprites, -110, -40 + i * 18, line);
            }
            draw_line(text_gen, text_sprites, -110, 58, "B: Back to Town");
            if(bn::keypad::b_pressed())
            {
                scene = Scene::TOWN;
                menu_cursor = 0;
            }
        }
        else if(scene == Scene::LINK_ARENA)
        {
            hoa::LinkCable::send_packet(hoa::LinkPacketType::PING, hero.level);
            hoa::LinkStatus ls = hoa::LinkCable::poll();

            text_gen.set_center_alignment();
            draw_line(text_gen, text_sprites, 0, -45, "LINK CABLE ARENA");
            if(ls.connected)
            {
                bn::string<40> info;
                info.append("Connected! Players: ");
                info.append(bn::to_string<2>(ls.player_count));
                draw_line(text_gen, text_sprites, 0, -10, info);
            }
            else
            {
                draw_line(text_gen, text_sprites, 0, -10, "Waiting for Player 2...");
                draw_line(text_gen, text_sprites, 0, 10, "(GBA Link / Netplay)");
            }
            draw_line(text_gen, text_sprites, 0, 50, "B: Back to Town");

            if(bn::keypad::b_pressed())
            {
                scene = Scene::TOWN;
                menu_cursor = 0;
            }
        }

        bn::core::update();
    }
}
