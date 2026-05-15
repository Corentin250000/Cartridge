/*
** EPITECH PROJECT, 2026
** qix_logic.c
** File description:
** Cartridge_mirror
*/

/**
 * @file qix_logic.c
 * @brief Qix per-frame gameplay input logic.
 */

#include "qix_game.h"
#include "audio.h"
#include "app.h"
#include "qix_enemy.h"
#include "memory.h"

#define QIX_GAME_MUSIC_LENGTH ((uint8_t)48u)

static const uint8_t g_qix_game_music[QIX_GAME_MUSIC_LENGTH][AUDIO_REG_COUNT] = {
    {0x00, 0x80, 0xF2, 0x15, 0x87},
    {0x00, 0x80, 0xF2, 0x21, 0x87},
    {0x00, 0x80, 0xF2, 0x2D, 0x87},
    {0x00, 0x80, 0xF2, 0x39, 0x87},
    {0x00, 0x80, 0xF2, 0x2D, 0x87},
    {0x00, 0x80, 0xF2, 0x21, 0x87},
    {0x00, 0x80, 0xF2, 0x15, 0x87},
    {0x00, 0x80, 0xF2, 0x09, 0x87},

    {0x00, 0x80, 0xF2, 0x15, 0x87},
    {0x00, 0x80, 0xF2, 0x21, 0x87},
    {0x00, 0x80, 0xF2, 0x39, 0x87},
    {0x00, 0x80, 0xF2, 0x45, 0x87},

    {0x00, 0x80, 0xF2, 0x39, 0x87},
    {0x00, 0x80, 0xF2, 0x21, 0x87},
    {0x00, 0x80, 0xF2, 0x15, 0x87},
    {0x00, 0x80, 0xF2, 0x05, 0x87},

    {0x00, 0x80, 0xF2, 0x11, 0x87},
    {0x00, 0x80, 0xF2, 0x1D, 0x87},
    {0x00, 0x80, 0xF2, 0x29, 0x87},
    {0x00, 0x80, 0xF2, 0x35, 0x87},

    {0x00, 0x80, 0xF2, 0x29, 0x87},
    {0x00, 0x80, 0xF2, 0x1D, 0x87},
    {0x00, 0x80, 0xF2, 0x11, 0x87},
    {0x00, 0x80, 0xF2, 0x05, 0x87},

    {0x00, 0x80, 0xF2, 0x15, 0x87},
    {0x00, 0x80, 0xF2, 0x29, 0x87},
    {0x00, 0x80, 0xF2, 0x45, 0x87},
    {0x00, 0x80, 0xF2, 0x59, 0x87},

    {0x00, 0x80, 0xF2, 0x45, 0x87},
    {0x00, 0x80, 0xF2, 0x29, 0x87},
    {0x00, 0x80, 0xF2, 0x15, 0x87},
    {0x00, 0x80, 0xF2, 0x09, 0x87},

    {0x00, 0x80, 0xF2, 0x05, 0x87},
    {0x00, 0x80, 0xF2, 0x11, 0x87},
    {0x00, 0x80, 0xF2, 0x21, 0x87},
    {0x00, 0x80, 0xF2, 0x39, 0x87},

    {0x00, 0x80, 0xF2, 0x21, 0x87},
    {0x00, 0x80, 0xF2, 0x11, 0x87},
    {0x00, 0x80, 0xF2, 0x05, 0x87},
    {0x00, 0x80, 0xF2, 0x00, 0x00},

    {0x00, 0x80, 0xF2, 0x15, 0x87},
    {0x00, 0x80, 0xF2, 0x21, 0x87},
    {0x00, 0x80, 0xF2, 0x2D, 0x87},
    {0x00, 0x80, 0xF2, 0x39, 0x87},

    {0x00, 0x80, 0xF2, 0x2D, 0x87},
    {0x00, 0x80, 0xF2, 0x21, 0x87},
    {0x00, 0x80, 0xF2, 0x15, 0x87},
    {0x00, 0x80, 0xF2, 0x00, 0x00}
};

static uint8_t g_qix_flood_queue[QIX_INNER_SIZE];

static void qix_copy_tag(char *dest, const char *source)
{
    for (uint8_t i = 0u; i < QIX_TAG_SIZE; i++)
        dest[i] = source[i];
}

static void qix_add_score(qix_state_t *state, uint16_t amount)
{
    if ((uint16_t)(0xFFFFu - state->score) < amount)
        state->score = 0xFFFFu;
    else
        state->score = (uint16_t)(state->score + amount);
}

static uint8_t qix_level_quota(uint8_t level)
{
    uint8_t quota = (uint8_t)(QIX_CAPTURE_TARGET + (uint8_t)(level * 3u));

    if (quota > QIX_QUOTA_MAX)
        return QIX_QUOTA_MAX;
    return quota;
}

static uint8_t qix_level_sparx_count(uint8_t level)
{
    uint8_t count = (uint8_t)(1u + (uint8_t)(level >> 1));

    if (count > QIX_SPARX_COUNT)
        return QIX_SPARX_COUNT;
    return count;
}

static uint8_t qix_level_enemy_speed(uint8_t level)
{
    uint8_t speed = (uint8_t)(1u + (uint8_t)(level / 4u));

    if (speed > 4u)
        return 4u;
    return speed;
}

static uint8_t qix_find_lowest_score_slot(qix_state_t *state)
{
    uint8_t lowest = 0u;

    for (uint8_t i = 1u; i < QIX_LEADERBOARD_ENTRY_COUNT; i++) {
        if (state->data.slots[i].score < state->data.slots[lowest].score)
            lowest = i;
    }
    return lowest;
}

static void qix_save_score(qix_state_t *state)
{
    uint8_t slot = 0u;

    if (!state)
        return;
    slot = qix_find_lowest_score_slot(state);
    if (state->score > state->data.slots[slot].score) {
        qix_copy_tag(state->data.slots[slot].tag, state->data.current_tag);
        state->data.slots[slot].score = state->score;
    }
    memory_save_data(QIX_GAME_NAME, &state->data,
        (uint16_t)sizeof(state->data));
}

static uint16_t qix_board_index(uint8_t x, uint8_t y)
{
    return (uint16_t)((uint16_t)y * QIX_GRID_WIDTH + x);
}

static uint8_t qix_inner_index(uint8_t x, uint8_t y)
{
    return (uint8_t)((uint8_t)(y - 1u) * QIX_INNER_WIDTH +
        (uint8_t)(x - 1u));
}

static void qix_player_set_grid(qix_state_t *state, uint8_t x, uint8_t y)
{
    qix_sprite_t *player = &state->sprites[QIX_PLAYER_SPRITE_INDEX];

    state->player_grid_x = x;
    state->player_grid_y = y;
    player->x = (uint8_t)(QIX_MIN_X + (uint8_t)(x << 3));
    player->y = (uint8_t)(QIX_ARENA_MIN_Y + (uint8_t)(y << 3));
}

static uint8_t qix_enemy_grid_x(qix_state_t *state)
{
    if (state->enemy.x <= QIX_MIN_X)
        return 0u;
    return (uint8_t)((state->enemy.x - QIX_MIN_X) >> 3);
}

static uint8_t qix_enemy_grid_y(qix_state_t *state)
{
    if (state->enemy.y <= QIX_ARENA_MIN_Y)
        return 0u;
    return (uint8_t)((state->enemy.y - QIX_ARENA_MIN_Y) >> 3);
}

static void qix_reset_board(qix_state_t *state)
{
    uint16_t index = 0u;

    for (uint8_t y = 0u; y < QIX_GRID_HEIGHT; y++) {
        for (uint8_t x = 0u; x < QIX_GRID_WIDTH; x++) {
            index = qix_board_index(x, y);
            if (x == 0u || x == QIX_GRID_WIDTH - 1u ||
                y == 0u || y == QIX_GRID_HEIGHT - 1u)
                state->board[index] = QIX_CELL_WALL;
            else
                state->board[index] = QIX_CELL_EMPTY;
        }
    }
    state->board_dirty++;
}

static void qix_reset_round(qix_state_t *state)
{
    qix_sprite_t *sparx = NULL;

    for (uint16_t i = 0u; i < QIX_GRID_SIZE; i++) {
        if (state->board[i] == QIX_CELL_TRAIL)
            state->board[i] = QIX_CELL_EMPTY;
    }
    state->drawing = false;
    state->move_tick = 0u;
    qix_player_set_grid(state, (uint8_t)(QIX_GRID_WIDTH >> 1),
        (uint8_t)(QIX_GRID_HEIGHT - 1u));
    for (uint8_t i = 0u; i < QIX_SPARX_COUNT; i++) {
        sparx = &state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)];
        sparx->visible = i < state->sparx_count;
        sparx->x = (i == 1u) ? (uint8_t)(QIX_MAX_X + 3u) :
            (uint8_t)(QIX_MIN_X - 3u);
        sparx->y = (i == 2u) ? (uint8_t)(QIX_MAX_Y + 3u) :
            (uint8_t)(QIX_ARENA_MIN_Y - 3u);
    }
    state->sparx_direction[0] = QIX_SPARX_RIGHT;
    state->sparx_direction[1] = QIX_SPARX_LEFT;
    state->sparx_direction[2] = QIX_SPARX_UP;
    qix_enemy_init(&state->enemy, qix_level_enemy_speed(state->level),
        (uint16_t)(sys_time + state->score + state->level));
    state->board_dirty++;
}

static void qix_player_die(qix_state_t *state)
{
    if (state->nb_lifes > 0u)
        state->nb_lifes--;
    if (state->nb_lifes == 0u) {
        state->game_over = true;
        qix_save_score(state);
    }
    qix_reset_round(state);
}

static uint8_t qix_is_blocker(uint8_t cell)
{
    return cell == QIX_CELL_WALL || cell == QIX_CELL_TRAIL ||
        cell == QIX_CELL_FILL;
}

static void qix_try_mark_flood(qix_state_t *state, uint8_t x, uint8_t y,
    uint8_t *tail)
{
    uint16_t index = qix_board_index(x, y);

    if (x == 0u || x == QIX_GRID_WIDTH - 1u ||
        y == 0u || y == QIX_GRID_HEIGHT - 1u)
        return;
    if (!qix_is_blocker(state->board[index]) &&
        !(state->board[index] & QIX_CELL_MARK)) {
        state->board[index] |= QIX_CELL_MARK;
        g_qix_flood_queue[*tail] = qix_inner_index(x, y);
        (*tail)++;
    }
}

static void qix_flood_from_enemy(qix_state_t *state)
{
    uint8_t head = 0u;
    uint8_t tail = 0u;
    uint8_t ex = qix_enemy_grid_x(state);
    uint8_t ey = qix_enemy_grid_y(state);
    uint8_t packed = 0u;
    uint8_t x = 0u;
    uint8_t y = 0u;

    if (ex == 0u)
        ex = 1u;
    else if (ex >= QIX_GRID_WIDTH - 1u)
        ex = QIX_GRID_WIDTH - 2u;
    if (ey == 0u)
        ey = 1u;
    else if (ey >= QIX_GRID_HEIGHT - 1u)
        ey = QIX_GRID_HEIGHT - 2u;
    qix_try_mark_flood(state, ex, ey, &tail);
    while (head != tail) {
        packed = g_qix_flood_queue[head++];
        x = (uint8_t)((packed % QIX_INNER_WIDTH) + 1u);
        y = (uint8_t)((packed / QIX_INNER_WIDTH) + 1u);
        qix_try_mark_flood(state, (uint8_t)(x - 1u), y, &tail);
        qix_try_mark_flood(state, (uint8_t)(x + 1u), y, &tail);
        qix_try_mark_flood(state, x, (uint8_t)(y - 1u), &tail);
        qix_try_mark_flood(state, x, (uint8_t)(y + 1u), &tail);
    }
}

static void qix_claim_area(qix_state_t *state)
{
    uint16_t captured = 0u;
    uint16_t safe = 0u;
    uint8_t cell = 0u;
    uint16_t index = 0u;

    qix_flood_from_enemy(state);
    for (uint8_t y = 0u; y < QIX_GRID_HEIGHT; y++) {
        for (uint8_t x = 0u; x < QIX_GRID_WIDTH; x++) {
            index = qix_board_index(x, y);
            cell = state->board[index];
            if (cell == QIX_CELL_TRAIL)
                state->board[index] = QIX_CELL_WALL;
            else if ((cell & QIX_CELL_MARK) != 0u)
                state->board[index] = (uint8_t)(cell & ~QIX_CELL_MARK);
            else if (cell == QIX_CELL_EMPTY) {
                state->board[index] = QIX_CELL_FILL;
                captured++;
            }
            if (x > 0u && x < QIX_GRID_WIDTH - 1u &&
                y > 0u && y < QIX_GRID_HEIGHT - 1u &&
                state->board[index] != QIX_CELL_EMPTY)
                safe++;
        }
    }
    state->drawing = false;
    state->captured_zone = (uint8_t)((safe * 100u) /
        ((QIX_GRID_WIDTH - 2u) * (QIX_GRID_HEIGHT - 2u)));
    qix_add_score(state, (uint16_t)(captured * (uint16_t)(8u + state->level)));
    state->board_dirty++;
    if (state->captured_zone >= state->quota) {
        qix_add_score(state, (uint16_t)(state->quota * 20u));
        qix_add_score(state, (uint16_t)(state->nb_lifes * 250u));
        if (state->level < QIX_LEVEL_MAX)
            state->level++;
        state->quota = qix_level_quota(state->level);
        state->sparx_count = qix_level_sparx_count(state->level);
        state->captured_zone = 0u;
        qix_reset_board(state);
        qix_reset_round(state);
    }
}

static uint8_t qix_get_direction(input_t *input, int8_t *dx, int8_t *dy)
{
    *dx = 0;
    *dy = 0;
    if (input_held(input, J_LEFT))
        *dx = -1;
    else if (input_held(input, J_RIGHT))
        *dx = 1;
    else if (input_held(input, J_UP))
        *dy = -1;
    else if (input_held(input, J_DOWN))
        *dy = 1;
    return (*dx != 0 || *dy != 0);
}

static void qix_try_move_player(qix_state_t *state, input_t *input)
{
    int8_t dx = 0;
    int8_t dy = 0;
    int8_t nx = 0;
    int8_t ny = 0;
    uint8_t cell = 0u;

    if (!qix_get_direction(input, &dx, &dy))
        return;
    state->move_tick++;
    if (state->move_tick < QIX_MOVE_DELAY)
        return;
    state->move_tick = 0u;
    nx = (int8_t)state->player_grid_x + dx;
    ny = (int8_t)state->player_grid_y + dy;
    if (nx < 0 || nx >= (int8_t)QIX_GRID_WIDTH ||
        ny < 0 || ny >= (int8_t)QIX_GRID_HEIGHT)
        return;
    cell = state->board[qix_board_index((uint8_t)nx, (uint8_t)ny)];
    if (state->drawing && cell == QIX_CELL_TRAIL) {
        qix_player_die(state);
        return;
    }
    if (!state->drawing && cell == QIX_CELL_EMPTY)
        state->drawing = true;
    qix_player_set_grid(state, (uint8_t)nx, (uint8_t)ny);
    if (state->drawing && cell == QIX_CELL_EMPTY) {
        state->board[qix_board_index((uint8_t)nx, (uint8_t)ny)] =
            QIX_CELL_TRAIL;
        state->board_dirty++;
    } else if (state->drawing && qix_is_blocker(cell))
        qix_claim_area(state);
}

static uint8_t qix_sprite_near(uint8_t ax, uint8_t ay, uint8_t bx, uint8_t by,
    uint8_t distance)
{
    uint8_t dx = (ax > bx) ? (uint8_t)(ax - bx) : (uint8_t)(bx - ax);
    uint8_t dy = (ay > by) ? (uint8_t)(ay - by) : (uint8_t)(by - ay);

    return dx <= distance && dy <= distance;
}

static void qix_check_hazards(qix_state_t *state)
{
    qix_sprite_t *player = &state->sprites[QIX_PLAYER_SPRITE_INDEX];
    qix_sprite_t *sparx = NULL;
    uint8_t enemy_cell = state->board[qix_board_index(qix_enemy_grid_x(state),
        qix_enemy_grid_y(state))];

    if (qix_sprite_near(player->x, player->y, state->enemy.x, state->enemy.y,
        7u)) {
        qix_player_die(state);
        return;
    }
    for (uint8_t i = 0u; i < state->sparx_count; i++) {
        sparx = &state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)];
        if (qix_sprite_near(player->x, player->y, sparx->x, sparx->y, 5u)) {
            qix_player_die(state);
            return;
        }
    }
    if (state->drawing && enemy_cell == QIX_CELL_TRAIL)
        qix_player_die(state);
}

static void qix_keep_enemy_in_open_area(qix_state_t *state, uint8_t previous_x,
    uint8_t previous_y)
{
    uint8_t cell = state->board[qix_board_index(qix_enemy_grid_x(state),
        qix_enemy_grid_y(state))];

    if (cell == QIX_CELL_EMPTY || cell == QIX_CELL_TRAIL)
        return;
    state->enemy.x = previous_x;
    state->enemy.y = previous_y;
    state->enemy.dx = (int8_t)(-state->enemy.dx);
    state->enemy.dy = (int8_t)(-state->enemy.dy);
}

static void qix_game_update_sparx(qix_state_t *state)
{
    qix_sprite_t *sparx = NULL;

    if (!state)
        return;
    state->sparx_move_tick++;
    if (state->sparx_move_tick < (state->level < 8u ? 2u : 1u))
        return;
    state->sparx_move_tick = 0x00u;
    for (uint8_t i = 0u; i < QIX_SPARX_COUNT; i++) {
        sparx = &state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)];
        sparx->visible = i < state->sparx_count;
        if (!sparx->visible)
            continue;
        if (state->sparx_direction[i] == QIX_SPARX_RIGHT) {
            if (sparx->x < QIX_MAX_X + 3u)
                sparx->x++;
            else {
                state->sparx_direction[i] = QIX_SPARX_DOWN;
                sparx->y++;
            }
        } else if (state->sparx_direction[i] == QIX_SPARX_DOWN) {
            if (sparx->y < QIX_MAX_Y + 3u)
                sparx->y++;
            else {
                state->sparx_direction[i] = QIX_SPARX_LEFT;
                sparx->x--;
            }
        } else if (state->sparx_direction[i] == QIX_SPARX_LEFT) {
            if (sparx->x > QIX_MIN_X - 3u)
                sparx->x--;
            else {
                state->sparx_direction[i] = QIX_SPARX_UP;
                sparx->y--;
            }
        } else {
            if (sparx->y > QIX_ARENA_MIN_Y - 3u)
                sparx->y--;
            else {
                state->sparx_direction[i] = QIX_SPARX_RIGHT;
                sparx->x++;
            }
        }
    }
    state->sparx_frame++;
    if (state->sparx_frame >= 6u)
        state->sparx_frame = 0u;
}

void qix_game_update(qix_state_t *state, input_t *input, app_t *app)
{
    uint8_t old_enemy_x = 0u;
    uint8_t old_enemy_y = 0u;

    if (!state || !input || !app)
        return;
    if (app->audio.current_music_table != g_qix_game_music)
        audio_set_music(&app->audio, g_qix_game_music, QIX_GAME_MUSIC_LENGTH);
    if (input_pressed(input, J_START)) {
        qix_save_score(state);
        state->menu_requested = true;
        return;
    }
    if (state->nb_lifes == 0u) {
        if (input_pressed(input, J_A) || input_pressed(input, J_B) ||
            input_pressed(input, J_START))
            state->menu_requested = true;
        return;
    }
    qix_try_move_player(state, input);
    qix_game_update_sparx(state);
    old_enemy_x = state->enemy.x;
    old_enemy_y = state->enemy.y;
    qix_enemy_update(&state->enemy,
        (uint8_t)(QIX_MIN_X + 4u), (uint8_t)(QIX_MAX_X - 4u),
        (uint8_t)(QIX_ARENA_MIN_Y + 4u), (uint8_t)(QIX_MAX_Y - 4u));
    qix_keep_enemy_in_open_area(state, old_enemy_x, old_enemy_y);
    qix_check_hazards(state);
}
