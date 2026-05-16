/*
** EPITECH PROJECT, 2026
** persona_game.h
** File description:
** Cartridge_mirror
*/

/**
 * @file persona_game.h
 * @brief Persona battle game data model, save format, and scene API.
 */

#ifndef PERSONA_GAME_H_
#define PERSONA_GAME_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "scene.h"
#include "input.h"
#include "render.h"

/** @brief Stable registry and save-system name for Persona. */
#define PERSONA_GAME_NAME "Persona"
/** @brief Serialized Persona save payload size. */
#define PERSONA_SIZE (12u)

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

/** @brief Element types used for spell affinity resolution. */
typedef enum {
    /** @brief Physical attacks. */
    ELEM_PHYS = 0,
    /** @brief Fire spells. */
    ELEM_FIRE = 1,
    /** @brief Ice spells. */
    ELEM_ICE = 2,
    /** @brief Electric spells. */
    ELEM_ELEC = 3,
    /** @brief Wind spells. */
    ELEM_WIND = 4,
    /** @brief Light spells. */
    ELEM_LIGHT = 5,
    /** @brief Dark spells. */
    ELEM_DARK = 6,
    /** @brief Number of element entries. */
    ELEM_COUNT
} element_t;

/** @brief Spell identifiers available to Persona combatants. */
typedef enum {
    /** @brief Empty spell slot. */
    SPELL_NONE = 0,
    /** @brief Physical attack spell entry. */
    SPELL_PHYS,
    /** @brief Fire spell. */
    SPELL_AGI,
    /** @brief Ice spell. */
    SPELL_BUFU,
    /** @brief Electric spell. */
    SPELL_ZIO,
    /** @brief Wind spell. */
    SPELL_GARU,
    /** @brief Light damage spell. */
    SPELL_HAMA,
    /** @brief Dark damage spell. */
    SPELL_MUDO,
    /** @brief Single-target heal spell. */
    SPELL_DIA,
    /** @brief Stronger heal spell. */
    SPELL_MEDIA,
    /** @brief Number of spell entries. */
    SPELL_COUNT
} spell_id_t;

/** @brief Static spell definition. */
typedef struct {
    /** @brief Spell id. */
    spell_id_t id;
    /** @brief Display name. */
    const char *name;
    /** @brief Element used for affinity checks. */
    element_t element;
    /** @brief SP cost. */
    uint8_t cost;
    /** @brief Base damage or healing power. */
    uint8_t power;
    /** @brief True when the spell restores HP instead of dealing damage. */
    bool heals;
} spell_t;

/** @brief Static Persona definition. */
typedef struct {
    /** @brief Display name. */
    const char *name;
    /** @brief Maximum HP when used by a combatant. */
    uint8_t max_hp;
    /** @brief Maximum SP when used by a combatant. */
    uint8_t max_sp;
    /** @brief Element affinity table: -1 weak, 0 neutral, 1 resist. */
    int8_t elem_affinity[ELEM_COUNT];
    /** @brief Spell ids available to this Persona. */
    spell_id_t spells[PERSONA_SPELL_SLOT_COUNT];
} persona_def_t;

/** @brief Static item definition. */
typedef struct {
    /** @brief Display name. */
    const char *name;
    /** @brief HP restored when used. */
    uint8_t heal_amount;
    /** @brief SP restored when used. */
    uint8_t sp_restore;
} item_def_t;

/** @brief Complete Persona SRAM payload. */
typedef struct persona_save_s {
    /** @brief Index of the current fight. */
    uint8_t current_fight_idx;
    /** @brief Persisted player HP. */
    uint8_t hp;
    /** @brief Persisted player max HP. */
    uint8_t max_hp;
    /** @brief Persisted player SP. */
    uint8_t sp;
    /** @brief Persisted player max SP. */
    uint8_t max_sp;
    /** @brief Persona unlock bitfield, one bit per Persona definition. */
    uint16_t unlocked_personas;
    /** @brief Currently equipped Persona index. */
    uint8_t equipped_persona_idx;
    /** @brief Inventory counts per item definition. */
    uint8_t items[PERSONA_ITEM_COUNT];
} persona_save_t;

/** @brief Mutable combat stats for one fighter. */
typedef struct {
    /** @brief Current HP. */
    uint8_t hp;
    /** @brief Maximum HP. */
    uint8_t max_hp;
    /** @brief Current SP. */
    uint8_t sp;
    /** @brief Maximum SP. */
    uint8_t max_sp;
    /** @brief Index into `g_personas`. */
    uint8_t persona_idx;
} battle_entity_t;

/** @brief Animation phase for a combat action. */
typedef enum {
    /** @brief No action animation active. */
    ATTACK_ANIM_NONE = 0,
    /** @brief Wind-up frame phase. */
    ATTACK_ANIM_CHARGE = 1,
    /** @brief Strike frame phase. */
    ATTACK_ANIM_STRIKE = 2,
    /** @brief Return-to-idle frame phase. */
    ATTACK_ANIM_RECOVER = 3,
    /** @brief Hit reaction phase. */
    ATTACK_ANIM_HIT = 4
} attack_animation_t;

/** @brief Runtime state for an active Persona battle. */
typedef struct {
    /** @brief Player combat stats. */
    battle_entity_t player;
    /** @brief Enemy combat stats. */
    battle_entity_t enemy;
    /** @brief Current player animation phase. */
    attack_animation_t player_anim;
    /** @brief Current enemy animation phase. */
    attack_animation_t enemy_anim;
    /** @brief True when the current action belongs to the enemy. */
    bool action_is_enemy;
    /** @brief Affinity result of the latest resolved action. */
    int8_t last_affinity;
    /** @brief Whether latest affinity feedback applies to the player. */
    bool last_affinity_is_player;
    /** @brief True while player input is accepted for the turn. */
    bool player_turn;
    /** @brief True while the combat screen is active. */
    bool in_fight;
    /** @brief True while the Persona selection submenu is open. */
    bool in_persona_menu;
    /** @brief True while the spell submenu is open. */
    bool in_spell_menu;
    /** @brief True while the item submenu is open. */
    bool in_item_menu;
    /** @brief Current root menu cursor. */
    uint8_t menu_idx;
    /** @brief Current spell menu cursor. */
    uint8_t spell_idx;
    /** @brief Current item menu cursor. */
    uint8_t item_idx;
    /** @brief True when the player is guarding until the next enemy action. */
    bool guarding;
    /** @brief Animation frame timer. */
    uint8_t anim_timer;
    /** @brief Delay before turn resolution continues. */
    uint8_t turn_delay_timer;
    /** @brief True when an enemy action is queued after a delay. */
    bool enemy_turn_pending;
    /** @brief Tick used by idle sprite animation. */
    uint8_t idle_anim_tick;
} battle_state_t;

/** @brief Complete runtime state for the Persona scene. */
typedef struct persona_state_s {
    /** @brief True after video/resources have been initialized. */
    bool initialized;
    /** @brief Persistent player progression data. */
    persona_save_t data;
    /** @brief Current battle state. */
    battle_state_t battle;
    /** @brief Current battle/menu message. */
    char message[19];
    /** @brief True while the intro text panel is active. */
    bool intro_active;
    /** @brief Current intro text step. */
    uint8_t intro_step;
    /** @brief Typewriter state for intro text. */
    render_typewriter_t intro_writer;
    /** @brief True when Persona should return to its menu scene. */
    bool request_menu;
    /** @brief True when victory acknowledgement input can advance. */
    bool win_ack_ready;
} persona_state_t;

/** @brief Cached text-rendering state used to skip unchanged row redraws. */
typedef struct {
    /** @brief True after the cache has been populated. */
    bool ready;
    /** @brief Cached enemy Persona index. */
    uint8_t enemy_persona_idx;
    /** @brief Cached enemy HP. */
    uint8_t enemy_hp;
    /** @brief Cached enemy SP. */
    uint8_t enemy_sp;
    /** @brief Cached player Persona index. */
    uint8_t player_persona_idx;
    /** @brief Cached player HP. */
    uint8_t player_hp;
    /** @brief Cached player SP. */
    uint8_t player_sp;
    /** @brief Cached current fight index. */
    uint8_t current_fight_idx;
    /** @brief Cached Persona unlock bitfield. */
    uint16_t unlocked_personas;
    /** @brief Cached item counts. */
    uint8_t items[PERSONA_ITEM_COUNT];
    /** @brief Cached message row text. */
    char message[19];
    /** @brief Cached latest affinity result. */
    int8_t last_affinity;
    /** @brief Cached owner flag for latest affinity feedback. */
    bool last_affinity_is_player;
    /** @brief Cached battle visibility flag. */
    bool in_fight;
    /** @brief Cached Persona submenu flag. */
    bool in_persona_menu;
    /** @brief Cached spell submenu flag. */
    bool in_spell_menu;
    /** @brief Cached item submenu flag. */
    bool in_item_menu;
    /** @brief Cached root menu cursor. */
    uint8_t menu_idx;
    /** @brief Cached spell menu cursor. */
    uint8_t spell_idx;
    /** @brief Cached item menu cursor. */
    uint8_t item_idx;
    /** @brief Cached animation timer. */
    uint8_t anim_timer;
    /** @brief Cached turn delay timer. */
    uint8_t turn_delay_timer;
    /** @brief Cached enemy-turn pending flag. */
    bool enemy_turn_pending;
    /** @brief Cached intro active flag. */
    bool intro_active;
    /** @brief Cached intro step. */
    uint8_t intro_step;
    /** @brief Cached intro revealed character count. */
    uint8_t intro_revealed;
} persona_text_cache_t;

/** @brief Spell definition table. */
extern const spell_t g_spells[SPELL_COUNT];
/** @brief Persona definition table. */
extern const persona_def_t g_personas[PERSONA_COUNT];
/** @brief Item definition table. */
extern const item_def_t g_items[4];
/** @brief Text row staging buffer rendered to background tiles. */
extern char g_rows[PERSONA_ROW_COUNT][PERSONA_ROW_WIDTH + 1u];

/** @brief Allocate and initialize the Persona scene object. */
scene_t *persona_game_create(void);
/** @brief Initialize Persona runtime state and video resources. */
void persona_game_ctor(persona_state_t *state);
/** @brief Tear down Persona runtime state. */
void persona_game_dtor(persona_state_t *state);
/** @brief Update Persona gameplay for one frame. */
void persona_game_update(persona_state_t *state, input_t *input);
/** @brief Render Persona for one frame. */
void persona_game_render(persona_state_t *state);
/** @brief Initialize Persona save data with default progression. */
void persona_init_data(persona_state_t *state);
/** @brief Clamp loaded Persona save bytes to valid gameplay ranges. */
void persona_sanitize_data(persona_state_t *state);
/** @brief Start a battle using the current fight index. */
void persona_start_fight(persona_state_t *state, battle_state_t *battle);
/** @brief Apply fight completion rewards to persistent state. */
void gain_victory_rewards(persona_state_t *state);
/** @brief Return a Persona's affinity for an element. */
int8_t get_affinity(const persona_def_t *persona, element_t elem);
/** @brief Subtract damage from a combat entity with floor-at-zero behavior. */
void apply_damage(battle_entity_t *target, uint8_t dmg);
/** @brief Handle player input while a battle/menu is active. */
void persona_handle_input(battle_state_t *battle, input_t *input, persona_state_t *state);
/** @brief Handle input while intro typewriter text is active. */
void persona_handle_intro_input(persona_state_t *state, input_t *input);
/** @brief Upload Persona-specific graphics assets to VRAM. */
void persona_load_assets(void);
/** @brief Return the background tile id for one Persona arena coordinate. */
uint8_t persona_bg_tile_at(uint8_t x, uint8_t y);
/** @brief Copy bounded text into a staged row buffer. */
void persona_copy(char *line, uint8_t pos, const char *text, uint8_t max);
/** @brief Write a two-digit unsigned value into a staged row buffer. */
void persona_write_u2(char *line, uint8_t pos, uint8_t value);
/** @brief Clear all staged Persona text rows. */
void persona_reset_rows(void);
/** @brief Invalidate the cached rendered row state. */
void persona_reset_row_cache(void);
/** @brief Check whether the row cache has been populated. */
bool persona_is_row_cache_ready(void);
/** @brief Flush staged Persona rows to the background tile map. */
void persona_flush_rows(void);
/** @brief Stage enemy name and resource text. */
void persona_draw_enemy_block(const persona_state_t *state);
/** @brief Stage player resource text. */
void persona_draw_player_stats(const persona_state_t *state);
/** @brief Stage the active Persona command menu. */
void persona_draw_menu(const persona_state_t *state);
/** @brief Draw Persona player/enemy metasprites. */
void persona_draw_sprites(const persona_state_t *state);
/** @brief Stage the current Persona message row. */
void persona_draw_message(const persona_state_t *state);
/** @brief Stage latest affinity feedback markers. */
void persona_draw_affinity(const persona_state_t *state);
/** @brief Return the character length of one intro text step. */
uint8_t persona_intro_length(uint8_t step);
/** @brief Compose the current battle message from actor and action strings. */
void persona_set_message(persona_state_t *state, const char *actor, const char *action);
/** @brief Clear latest affinity feedback markers. */
void persona_reset_affinity_feedback(battle_state_t *battle);
/** @brief Queue enemy turn execution after the turn delay. */
void persona_queue_enemy_turn(battle_state_t *battle);
/** @brief Resolve the player's attack action. */
void persona_player_attack(battle_state_t *battle, persona_state_t *state);
/** @brief Resolve the selected player spell. */
void persona_player_spell(battle_state_t *battle, persona_state_t *state);
/** @brief Resolve the selected player item. */
void persona_player_item(battle_state_t *battle, persona_state_t *state);
/** @brief Switch the player to the selected unlocked Persona. */
void persona_switch_current(battle_state_t *battle, persona_state_t *state);
/** @brief Resolve the enemy's queued turn. */
void persona_enemy_turn(persona_state_t *state);

#endif /* PERSONA_GAME_H_ */
