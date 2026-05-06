/*
** EPITECH PROJECT, 2026
** persona_render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include <gb/metasprites.h>
#include <string.h>
#include "persona_game.h"
#include "render.h"
#include "memory.h"

static persona_text_cache_t g_text_cache = {0};

static bool persona_text_dirty(const persona_state_t *state)
{
    bool dirty = false;

    if (!state)
        return false;
    if (!g_text_cache.ready)
        dirty = true;
    if (g_text_cache.enemy_persona_idx != state->battle.enemy.persona_idx)
        dirty = true;
    if (g_text_cache.enemy_hp != state->battle.enemy.hp)
        dirty = true;
    if (g_text_cache.enemy_sp != state->battle.enemy.sp)
        dirty = true;
    if (g_text_cache.player_persona_idx != state->battle.player.persona_idx)
        dirty = true;
    if (g_text_cache.player_hp != state->battle.player.hp)
        dirty = true;
    if (g_text_cache.player_sp != state->battle.player.sp)
        dirty = true;
    if (g_text_cache.current_fight_idx != state->data.current_fight_idx)
        dirty = true;
    if (g_text_cache.unlocked_personas != state->data.unlocked_personas)
        dirty = true;
    if (g_text_cache.in_fight != state->battle.in_fight)
        dirty = true;
    if (g_text_cache.in_persona_menu != state->battle.in_persona_menu)
        dirty = true;
    if (g_text_cache.in_spell_menu != state->battle.in_spell_menu)
        dirty = true;
    if (g_text_cache.in_item_menu != state->battle.in_item_menu)
        dirty = true;
    if (g_text_cache.menu_idx != state->battle.menu_idx)
        dirty = true;
    if (g_text_cache.spell_idx != state->battle.spell_idx)
        dirty = true;
    if (g_text_cache.item_idx != state->battle.item_idx)
        dirty = true;
    if (g_text_cache.anim_timer != state->battle.anim_timer)
        dirty = true;
    if (g_text_cache.turn_delay_timer != state->battle.turn_delay_timer)
        dirty = true;
    if (g_text_cache.enemy_turn_pending != state->battle.enemy_turn_pending)
        dirty = true;
    if (memcmp(g_text_cache.message, state->message, sizeof(state->message)) != 0)
        dirty = true;
    if (g_text_cache.last_affinity != state->battle.last_affinity)
        dirty = true;
    if (g_text_cache.last_affinity_is_player != state->battle.last_affinity_is_player)
        dirty = true;
    for (uint8_t i = 0u; i < PERSONA_ITEM_COUNT; i++) {
        if (g_text_cache.items[i] != state->data.items[i]) {
            dirty = true;
            break;
        }
    }
    g_text_cache.enemy_persona_idx = state->battle.enemy.persona_idx;
    g_text_cache.enemy_hp = state->battle.enemy.hp;
    g_text_cache.enemy_sp = state->battle.enemy.sp;
    g_text_cache.player_persona_idx = state->battle.player.persona_idx;
    g_text_cache.player_hp = state->battle.player.hp;
    g_text_cache.player_sp = state->battle.player.sp;
    g_text_cache.current_fight_idx = state->data.current_fight_idx;
    g_text_cache.unlocked_personas = state->data.unlocked_personas;
    for (uint8_t i = 0u; i < PERSONA_ITEM_COUNT; i++)
        g_text_cache.items[i] = state->data.items[i];
    g_text_cache.in_fight = state->battle.in_fight;
    g_text_cache.in_persona_menu = state->battle.in_persona_menu;
    g_text_cache.in_spell_menu = state->battle.in_spell_menu;
    g_text_cache.in_item_menu = state->battle.in_item_menu;
    g_text_cache.menu_idx = state->battle.menu_idx;
    g_text_cache.spell_idx = state->battle.spell_idx;
    g_text_cache.item_idx = state->battle.item_idx;
    g_text_cache.anim_timer = state->battle.anim_timer;
    g_text_cache.turn_delay_timer = state->battle.turn_delay_timer;
    g_text_cache.enemy_turn_pending = state->battle.enemy_turn_pending;
    memcpy(g_text_cache.message, state->message, sizeof(state->message));
    g_text_cache.last_affinity = state->battle.last_affinity;
    g_text_cache.last_affinity_is_player = state->battle.last_affinity_is_player;
    g_text_cache.ready = true;
    return dirty;
}

void persona_game_ctor(persona_state_t *state)
{
    uint16_t out_size = 0;

    if (!state)
        return;

    state->initialized = true;
    state->win_ack_ready = false;
    g_text_cache.ready = false;
    if (memory_load_data(PERSONA_GAME_NAME, &state->data,
        (uint16_t)sizeof(state->data), &out_size) == false ||
        out_size != sizeof(state->data)) {
        persona_init_data(state);
    }
    persona_start_fight(state, &state->battle);

    BGP_REG = 0xE4;
    OBP0_REG = 0xE4;
    OBP1_REG = 0x1B;
    SPRITES_8x8;

    wait_vbl_done();
    DISPLAY_OFF;
    persona_load_assets();
    render_reload_custom_font(NULL);

    SHOW_BKG;
    SHOW_SPRITES;
    wait_vbl_done();
    DISPLAY_ON;
}

void persona_game_dtor(persona_state_t *state)
{
    if (!state)
        return;

    hide_sprites_range(PERSONA_PLAYER_SPRITE_INDEX,
        (uint8_t)(PERSONA_PLAYER_SPRITE_INDEX + PERSONA_SPRITE_COUNT - 1u));
    HIDE_SPRITES;
    state->initialized = false;
    state->win_ack_ready = false;
    g_text_cache.ready = false;
}

void persona_game_render(persona_state_t *state)
{
    bool text_dirty = false;

    if (!state || !state->initialized)
        return;
    if (!persona_is_row_cache_ready())
        persona_reset_row_cache();
    text_dirty = persona_text_dirty(state);
    if (text_dirty) {
        persona_reset_rows();
        persona_draw_enemy_block(state);
        persona_draw_player_stats(state);
        persona_draw_menu(state);
        persona_draw_message(state);
        persona_draw_affinity(state);
        persona_flush_rows();
    }
    persona_draw_sprites(state);
}
