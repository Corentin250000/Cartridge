/*
** EPITECH PROJECT, 2026
** persona_battle_internal.h
** File description:
** Internal Persona battle helpers
*/

#ifndef PERSONA_BATTLE_INTERNAL_H_
#define PERSONA_BATTLE_INTERNAL_H_

#include "persona_game.h"

void persona_set_message(persona_state_t *state, const char *actor, const char *action);
void persona_reset_affinity_feedback(battle_state_t *battle);
void persona_queue_enemy_turn(battle_state_t *battle);
void persona_player_attack(battle_state_t *battle, persona_state_t *state);
void persona_player_spell(battle_state_t *battle, persona_state_t *state);
void persona_player_item(battle_state_t *battle, persona_state_t *state);
void persona_switch_current(battle_state_t *battle, persona_state_t *state);
void persona_enemy_turn(persona_state_t *state);

#endif /* PERSONA_BATTLE_INTERNAL_H_ */
