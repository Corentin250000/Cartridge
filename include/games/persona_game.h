/*
** EPITECH PROJECT, 2026
** persona_game.h
** File description:
** Cartridge_mirror
*/

#ifndef PERSONA_GAME_H_
#define PERSONA_GAME_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "scene.h"
#include "input.h"
#include "render.h"

#define PERSONA_GAME_NAME "Persona"

#define PERSONA_MIN_X ((uint8_t)8u)
#define PERSONA_MAX_X ((uint8_t)160u)
#define PERSONA_MIN_Y ((uint8_t)16u)
#define PERSONA_MAX_Y ((uint8_t)152u)
#define PERSONA_PLAYER_SPRITE_INDEX ((uint8_t)0u)
#define PERSONA_ENEMY_SPRITE_INDEX ((uint8_t)4u)
#define PERSONA_SPRITE_COUNT ((uint8_t)8u)
#define PERSONA_ACTION_COUNT 5u
#define PERSONA_SPELL_SLOT_COUNT 3u
#define PERSONA_ITEM_COUNT 4u
#define PERSONA_COUNT 6u
#define PERSONA_FIGHT_COUNT 5u
#define PERSONA_ROW_COUNT 18u
#define PERSONA_ROW_WIDTH 20u
#define PERSONA_MENU_X 10u
#define PERSONA_SPRITE_TILE_COUNT 144u

#define PERSONA_BG_TILE_START (CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT)
#define PERSONA_BG_TILE_COUNT 3u
#define PERSONA_BG_TILE_FLOOR ((uint8_t)(PERSONA_BG_TILE_START + 0u))
#define PERSONA_BG_TILE_WALL ((uint8_t)(PERSONA_BG_TILE_START + 1u))
#define PERSONA_BG_TILE_PILLAR ((uint8_t)(PERSONA_BG_TILE_START + 2u))
#define PERSONA_BG_PILLAR_PERIOD 7u
#define PERSONA_ARENA_TOP_ROW 0u
#define PERSONA_ARENA_BOTTOM_ROW (PERSONA_MENU_SEPARATOR_ROW - 1u)
#define PERSONA_ARENA_LEFT_COL 0u
#define PERSONA_ARENA_RIGHT_COL (PERSONA_ROW_WIDTH - 1u)

#define PERSONA_ENEMY_NAME_ROW 1u
#define PERSONA_ENEMY_HP_ROW 2u
#define PERSONA_ENEMY_SP_ROW 3u
#define PERSONA_PLAYER_PERSONA_ROW 12u
#define PERSONA_PLAYER_HP_ROW 13u
#define PERSONA_PLAYER_SP_ROW 14u
#define PERSONA_PLAYER_LEVEL_ROW 15u
#define PERSONA_MESSAGE_ROW 17u
#define PERSONA_ENEMY_AFFINITY_ROW 3u
#define PERSONA_ENEMY_AFFINITY_COL 12u
#define PERSONA_PLAYER_AFFINITY_ROW 5u
#define PERSONA_PLAYER_AFFINITY_COL 2u

#define PERSONA_TILES_PER_FRAME 4u
#define PERSONA_FRAMES_PER_ACTION 2u
#define PERSONA_ACTION_COUNT_FRAMES 3u
#define PERSONA_TILES_PER_PERSONA \
    (PERSONA_TILES_PER_FRAME * PERSONA_FRAMES_PER_ACTION * PERSONA_ACTION_COUNT_FRAMES)

#define PERSONA_MESSAGE_MAX 12u

#define PERSONA_MENU_SEPARATOR_ROW 11u
#define PERSONA_MENU_START_ROW 12u
#define PERSONA_MENU_BACK_ROW 16u
#define PERSONA_MENU_BACK_COL 11u
#define PERSONA_MENU_SEL_COL PERSONA_MENU_X
#define PERSONA_MENU_TEXT_COL ((uint8_t)(PERSONA_MENU_X + 1u))
#define PERSONA_ATTACK_ANIM_FRAMES 12u
#define PERSONA_ATTACK_ANIM_CHARGE_END 8u
#define PERSONA_ATTACK_ANIM_STRIKE_END 4u
#define PERSONA_TURN_DELAY_FRAMES 60u
#define PERSONA_INTRO_STEP_COUNT 6u
#define PERSONA_INTRO_LINE_COUNT 4u
#define PERSONA_INTRO_CHAR_DELAY 2u
#define PERSONA_PLAYER_BASE_X 36u
#define PERSONA_PLAYER_BASE_Y 68u
#define PERSONA_ENEMY_BASE_X 124u
#define PERSONA_ENEMY_BASE_Y 48u
#define PERSONA_ANIM_CHARGE_OFFSET 2u
#define PERSONA_ANIM_STRIKE_OFFSET 6u
#define PERSONA_ANIM_RECOVER_OFFSET 3u

typedef enum {
    ELEM_PHYS = 0,
    ELEM_FIRE = 1,
    ELEM_ICE = 2,
    ELEM_COUNT
} element_t;

typedef enum {
    SPELL_NONE = 0,
    SPELL_PHYS,
    SPELL_AGI, // fire
    SPELL_BUFU, // ice
    SPELL_COUNT
} spell_id_t;

typedef struct {
    spell_id_t id;
    const char *name;
    element_t element;
    uint8_t cost; // SP cost
    uint8_t power;
} spell_t;

typedef struct {
    const char *name;
    uint8_t max_hp;
    uint8_t max_sp;
    int8_t elem_affinity[ELEM_COUNT]; // -1: weak, 0: normal, 1: resist
    spell_id_t spells[PERSONA_SPELL_SLOT_COUNT];
} persona_def_t;

typedef struct {
    const char *name;
    uint8_t heal_amount;
    uint8_t sp_restore;
} item_def_t;

typedef struct persona_save_s {
    uint8_t current_fight_idx;     // Max 255
    uint8_t hp;                    // Max 255
    uint8_t max_hp;                // Max 255
    uint8_t sp;                    // Max 255
    uint8_t max_sp;                // Max 255
    uint16_t unlocked_personas;    // Bitfield: 1 bit per persona, bits 0..15
    uint8_t equipped_persona_idx;  // 0..15
    uint8_t items[PERSONA_ITEM_COUNT]; // Each entry 0..10
} persona_save_t;

typedef struct {
    uint8_t hp, max_hp, sp, max_sp;
    uint8_t persona_idx;
} battle_entity_t;

typedef enum {
    ATTACK_ANIM_NONE = 0,
    ATTACK_ANIM_CHARGE = 1,
    ATTACK_ANIM_STRIKE = 2,
    ATTACK_ANIM_RECOVER = 3,
    ATTACK_ANIM_HIT = 4
} attack_animation_t;

typedef struct {
    battle_entity_t player;
    battle_entity_t enemy;
    attack_animation_t player_anim;
    attack_animation_t enemy_anim;
    bool action_is_enemy;
    int8_t last_affinity;
    bool last_affinity_is_player;
    bool player_turn;
    bool in_fight;
    bool in_persona_menu;
    bool in_spell_menu;
    bool in_item_menu;
    uint8_t menu_idx;
    uint8_t spell_idx;
    uint8_t item_idx;
    bool guarding;
    uint8_t anim_timer;
    uint8_t turn_delay_timer;
    bool enemy_turn_pending;
    uint8_t idle_anim_tick;
} battle_state_t;

typedef struct persona_state_s {
    bool initialized;
    persona_save_t data;
    battle_state_t battle;
    char message[19];
    bool intro_active;
    uint8_t intro_step;
    render_typewriter_t intro_writer;
    bool request_menu;
    bool win_ack_ready;
} persona_state_t;

typedef struct {
    bool ready;
    uint8_t enemy_persona_idx;
    uint8_t enemy_hp;
    uint8_t enemy_sp;
    uint8_t player_persona_idx;
    uint8_t player_hp;
    uint8_t player_sp;
    uint8_t current_fight_idx;
    uint16_t unlocked_personas;
    uint8_t items[PERSONA_ITEM_COUNT];
    char message[19];
    int8_t last_affinity;
    bool last_affinity_is_player;
    bool in_fight;
    bool in_persona_menu;
    bool in_spell_menu;
    bool in_item_menu;
    uint8_t menu_idx;
    uint8_t spell_idx;
    uint8_t item_idx;
    uint8_t anim_timer;
    uint8_t turn_delay_timer;
    bool enemy_turn_pending;
    bool intro_active;
    uint8_t intro_step;
    uint8_t intro_revealed;
} persona_text_cache_t;

extern const spell_t g_spells[SPELL_COUNT];
extern const persona_def_t g_personas[PERSONA_COUNT];
extern const item_def_t g_items[4];
extern char g_rows[PERSONA_ROW_COUNT][PERSONA_ROW_WIDTH + 1u];

scene_t *persona_game_create(void);
void persona_game_ctor(persona_state_t *state);
void persona_game_dtor(persona_state_t *state);
void persona_game_update(persona_state_t *state, input_t *input);
void persona_game_render(persona_state_t *state);
void persona_init_data(persona_state_t *state);
void persona_start_fight(persona_state_t *state, battle_state_t *battle);
void gain_victory_rewards(persona_state_t *state);
int8_t get_affinity(const persona_def_t *persona, element_t elem);
void apply_damage(battle_entity_t *target, uint8_t dmg);
void persona_handle_input(battle_state_t *battle, input_t *input, persona_state_t *state);
void persona_handle_intro_input(persona_state_t *state, input_t *input);
void persona_load_assets(void);
uint8_t persona_bg_tile_at(uint8_t x, uint8_t y);
void persona_copy(char *line, uint8_t pos, const char *text, uint8_t max);
void persona_write_u2(char *line, uint8_t pos, uint8_t value);
void persona_reset_rows(void);
void persona_reset_row_cache(void);
bool persona_is_row_cache_ready(void);
void persona_flush_rows(void);
void persona_draw_enemy_block(const persona_state_t *state);
void persona_draw_player_stats(const persona_state_t *state);
void persona_draw_menu(const persona_state_t *state);
void persona_draw_sprites(const persona_state_t *state);
void persona_draw_message(const persona_state_t *state);
void persona_draw_affinity(const persona_state_t *state);
uint8_t persona_intro_length(uint8_t step);
void persona_set_message(persona_state_t *state, const char *actor, const char *action);
void persona_reset_affinity_feedback(battle_state_t *battle);
void persona_queue_enemy_turn(battle_state_t *battle);
void persona_player_attack(battle_state_t *battle, persona_state_t *state);
void persona_player_spell(battle_state_t *battle, persona_state_t *state);
void persona_player_item(battle_state_t *battle, persona_state_t *state);
void persona_switch_current(battle_state_t *battle, persona_state_t *state);
void persona_enemy_turn(persona_state_t *state);

#endif /* PERSONA_GAME_H_ */
