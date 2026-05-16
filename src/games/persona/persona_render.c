/*
** EPITECH PROJECT, 2026
** persona_render.c
** File description:
** Cartridge_mirror
*/

/**
 * @file persona_render.c
 * @brief Persona video lifecycle, redraw cache, and frame rendering.
 */

#include <gb/gb.h>
#include <gb/metasprites.h>
#include <string.h>
#include "persona_game.h"
#include "render.h"
#include "memory.h"

static persona_text_cache_t g_text_cache = {0};

static persona_text_cache_t persona_build_text_cache(const persona_state_t *state)
{
    persona_text_cache_t cache = {0};

    if (!state)
        return cache;
    cache.enemy_persona_idx = state->battle.enemy.persona_idx;
    cache.enemy_hp = state->battle.enemy.hp;
    cache.enemy_sp = state->battle.enemy.sp;
    cache.player_persona_idx = state->battle.player.persona_idx;
    cache.player_hp = state->battle.player.hp;
    cache.player_sp = state->battle.player.sp;
    cache.current_fight_idx = state->data.current_fight_idx;
    cache.unlocked_personas = state->data.unlocked_personas;
    for (uint8_t i = 0u; i < PERSONA_ITEM_COUNT; i++)
        cache.items[i] = state->data.items[i];
    memcpy(cache.message, state->message, sizeof(state->message));
    cache.last_affinity = state->battle.last_affinity;
    cache.last_affinity_is_player = state->battle.last_affinity_is_player;
    cache.in_fight = state->battle.in_fight;
    cache.in_persona_menu = state->battle.in_persona_menu;
    cache.in_spell_menu = state->battle.in_spell_menu;
    cache.in_item_menu = state->battle.in_item_menu;
    cache.menu_idx = state->battle.menu_idx;
    cache.spell_idx = state->battle.spell_idx;
    cache.item_idx = state->battle.item_idx;
    cache.anim_timer = state->battle.anim_timer;
    cache.turn_delay_timer = state->battle.turn_delay_timer;
    cache.enemy_turn_pending = state->battle.enemy_turn_pending;
    cache.intro_active = state->intro_active;
    cache.intro_step = state->intro_step;
    cache.intro_revealed = state->intro_writer.revealed;
    cache.ready = true;
    return cache;
}

static bool persona_text_dirty(const persona_state_t *state)
{
    persona_text_cache_t next = {0};
    bool dirty = false;

    if (!state)
        return false;
    next = persona_build_text_cache(state);
    dirty = !g_text_cache.ready ||
        memcmp(&g_text_cache, &next, sizeof(persona_text_cache_t)) != 0;
    g_text_cache = next;
    return dirty;
}

void persona_game_ctor(persona_state_t *state)
{
    uint16_t out_size = 0;
    bool new_game = false;

    if (!state)
        return;

    state->initialized = true;
    state->win_ack_ready = false;
    g_text_cache.ready = false;
    persona_reset_row_cache();
    if (memory_load_data(PERSONA_GAME_NAME, &state->data,
        (uint16_t)sizeof(state->data), &out_size) == false ||
        out_size != sizeof(state->data)) {
        persona_init_data(state);
        new_game = true;
    } else
        persona_sanitize_data(state);
    persona_start_fight(state, &state->battle);
    state->intro_active = new_game;
    state->intro_step = 0u;
    render_typewriter_reset(&state->intro_writer, PERSONA_INTRO_CHAR_DELAY);
    state->request_menu = false;

    BGP_REG = 0xE4;
    OBP0_REG = 0xE4;
    OBP1_REG = 0x1B;
    SPRITES_8x8;

    vsync();
    DISPLAY_OFF;
    persona_load_assets();
    render_reload_custom_font(NULL);

    SHOW_BKG;
    SHOW_SPRITES;
    vsync();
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
        if (!state->intro_active) {
            persona_draw_enemy_block(state);
            persona_draw_player_stats(state);
        }
        persona_draw_menu(state);
        if (!state->intro_active) {
            persona_draw_message(state);
            persona_draw_affinity(state);
        }
        persona_flush_rows();
    }
    persona_draw_sprites(state);
}
