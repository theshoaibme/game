/**
 * @file GameState.h
 * @brief Defines the global GameState enum for tracking the game's flow.
 */

#pragma once

/** @enum GameState
 * @brief Represents the major phases of the game lifecycle.
 */
enum class GameState { 
    StartMenu, /**< Main menu screen. */
    Playing,   /**< Active gameplay. */
    RoundOver, /**< End of a combat round. */
    GameOver   /**< Final game over screen. */
};
