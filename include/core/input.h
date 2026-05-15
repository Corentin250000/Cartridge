/*
** EPITECH PROJECT, 2026
** input.h
** File description:
** Cartridge_mirror
*/

/**
 * @file input.h
 * @brief Joypad polling and edge detection helpers.
 */

#ifndef INPUT_H_
#define INPUT_H_

#include <gb/gb.h>
#include <stdbool.h>

/** @brief Current and previous Game Boy joypad bitmasks. */
typedef struct input_s {
    /** @brief Joypad state captured during the previous poll. */
    uint8_t last_keys;
    /** @brief Joypad state captured during the current poll. */
    uint8_t keys;
} input_t;

/**
 * @brief Initialize an input state object.
 * @param input Input object to initialize.
 * @return `true` when initialized.
 */
bool input_ctor(input_t *input);

/**
 * @brief Destroy an input state object.
 * @param input Input object to destroy.
 */
void input_dtor(input_t *input);

/**
 * @brief Poll joypad hardware and update current/previous key state.
 * @param input Input object to update.
 */
void input_poll(input_t *input);

/**
 * @brief Test whether a key was pressed on this frame.
 * @param input Input state to inspect.
 * @param key Joypad bitmask such as `J_A` or `J_START`.
 * @return Non-zero when the key transitioned from released to held.
 */
static inline uint8_t input_pressed(input_t *input, uint8_t key)
{
    return (input->keys & key) && !(input->last_keys & key);
}

/**
 * @brief Test whether a key was released on this frame.
 * @param input Input state to inspect.
 * @param key Joypad bitmask such as `J_A` or `J_START`.
 * @return Non-zero when the key transitioned from held to released.
 */
static inline uint8_t input_released(input_t *input, uint8_t key)
{
    return !(input->keys & key) && (input->last_keys & key);
}

/**
 * @brief Test whether a key is currently held.
 * @param input Input state to inspect.
 * @param key Joypad bitmask such as `J_A` or `J_START`.
 * @return Non-zero when the key is held.
 */
static inline uint8_t input_held(input_t *input, uint8_t key)
{
    return (input->keys & key);
}

#endif /* INPUT_H_ */
