/*
** EPITECH PROJECT, 2026
** qix_render_hud.c
** File description:
** Qix HUD rendering
*/

#include <gb/gb.h>
#include "qix_render_hud.h"
#include "render.h"
#include "config.h"

void qix_render_topbar(qix_state_t *state, qix_render_cache_t *cache)
{
    char captured_zone[4];
    char score[7];

    render_draw_text(0, 1, "QIX");
    render_clear_text(4, 1, 3u);
    render_draw_text(4, 1, uint8_to_str(state->quota, captured_zone));
    render_draw_text(4 + my_strlen(captured_zone), 1, "%");
    for (uint8_t i = 0; i < 3u; i++) {
        if (i < state->nb_lifes) {
            set_sprite_tile((uint8_t)(QIX_LIFE_SPRITE_ID + i), 0);
            move_sprite((uint8_t)(QIX_LIFE_SPRITE_ID + i),
                62u + ((i + 1u) << 3), 24u);
        } else
            move_sprite((uint8_t)(QIX_LIFE_SPRITE_ID + i), 0, 0);
    }
    render_clear_text(11, 1, 4u);
    render_draw_text(11, 1, uint8_to_str(state->captured_zone, captured_zone));
    render_draw_text(11 + my_strlen(captured_zone), 1, "%");
    render_clear_text(15, 1, 5u);
    uint16_to_str(state->score, score);
    render_draw_text(20 - my_strlen(score), 1, score);
    cache->nb_lifes = state->nb_lifes;
    cache->captured_zone = state->captured_zone;
    cache->quota = state->quota;
    cache->score = state->score;
}

void qix_render_game_over(qix_state_t *state, qix_render_cache_t *cache)
{
    if (!state->game_over || cache->game_over == state->game_over)
        return;
    render_clear_text(5u, 8u, 10u);
    render_clear_text(5u, 9u, 10u);
    render_clear_text(6u, 10u, 10u);
    render_draw_text(5u, 8u, "GAME OVER");
    render_draw_text(6u, 10u, "PRESS A");
    cache->game_over = true;
}
