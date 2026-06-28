<img width="720" height="486" alt="DoorInteraction" src="https://github.com/user-attachments/assets/4cc2cf3f-2cc7-4a10-b38a-d5f97af86466" />

# UE5 Interaction System C++

A reusable first-person interaction system for Unreal Engine 5, built in C++.

This project is designed as a gameplay foundation for interactive objects such as doors, buttons, light switches, pickups, locked doors, contextual UI prompts, and proximity-based visual highlights. The goal is not only to demonstrate isolated C++ examples, but to provide a small interaction framework that can be expanded into different types of games.

## What this project does

This system allows the player to look at interactive objects, receive contextual UI feedback, and trigger gameplay behavior through a unified interaction flow.

Currently, the project supports:

- First-person interaction detection.
- Contextual interaction prompts.
- Interactable doors.
- Locked doors.
- Door unlocking through pickups.
- Buttons that trigger doors.
- Light switches connected to one or multiple lights.
- Proximity-based object highlighting using overlay materials.
- Blueprint test actors and debug maps for gameplay iteration.

<img width="720" height="486" alt="TraceDebug" src="https://github.com/user-attachments/assets/bad77179-0387-406b-9297-1c2a3b5384e3" />


## Possible use cases

This interaction system can be used as a foundation for several game genres.

### Horror games

The system fits naturally into horror gameplay loops built around locked doors, keys, switches, dark rooms, guided exploration, and tension-based progression. A player can find a key, unlock a blocked path, activate lights, or discover important interactable objects through proximity highlights.

### Puzzle games

Buttons, doors, light switches, and pickups can be combined into simple puzzle chains. For example, a button can open a door, a pickup can unlock a path, or a switch can control the lighting state of a room.

### Adventure games

The pickup and locked door flow can support classic adventure mechanics such as keys, access items, blocked areas, and environmental interaction.

### Immersive sims

The system is modular enough to support reusable interactable objects with contextual prompts. Objects can expose different behavior while still using the same player interaction flow.

### FPS prototypes

The project provides a useful base for first-person prototypes that need object interaction, UI prompts, doors, switches, buttons, pickups, and visual feedback without starting from scratch.

## Implemented mechanics

### First-person interaction

The player detects interactable objects through a first-person trace.

When the player looks at an interactable actor, the system stores it as the current interactable object and displays the appropriate interaction text.

### Contextual interaction UI

The UI prompt changes depending on the object and its current state.

Examples:

- `Open Door`
- `Close Door`
- `Locked`
- `Turn On Light`
- `Turn Off Light`
- `Key`

This makes interactables easier to read from the player's perspective and allows each object to communicate its current action clearly.

### Interactable doors

Doors can be opened and closed through interaction.

The door system uses timeline-driven movement, allowing the door animation to feel smoother than an instant state change. Doors also expose reusable behavior such as opening, closing, toggling, and unlocking.

<img width="720" height="486" alt="DoorInteraction" src="https://github.com/user-attachments/assets/5ccecaa5-4638-49e4-b710-4155010f0d99" />

### Locked doors

Doors can be configured as locked.

When locked, the player cannot open them manually. This allows the same door actor to be used for normal doors, blocked doors, key doors, and progression gates.


### Light switches

Light switches can control linked lights placed in the level.

A switch can be connected to one or multiple lights, making it useful for rooms, hallways, puzzle areas, horror scenes, or simple environmental feedback.

<img width="720" height="486" alt="LightSwitchInteraction" src="https://github.com/user-attachments/assets/8cb202e5-1794-4b0e-b62f-028716ef034f" />


### Buttons

Buttons can trigger assigned doors.

This creates a simple interaction chain where the player interacts with a button and the button controls another object in the level.

<img width="720" height="486" alt="ButtonInteraction" src="https://github.com/user-attachments/assets/bc92570b-732a-47e5-9be4-3c8d85d2b2e9" />


### Pickups / keys

Pickups can be linked to locked doors.

When the player interacts with a pickup, it can unlock the assigned door and remove itself from the level. This creates a basic key-and-door gameplay loop.

### Proximity highlight

Interactable objects can be visually highlighted when the player gets close to them.

The highlight system uses an overlay material to add a visible glow or outline-style effect over selected objects. This helps guide the player toward important interactive elements without requiring the player to already be aiming directly at them.

## Prototype content

The project includes Blueprint assets and maps for testing different interaction scenarios.

Current prototype content includes:

- Basic interactable door testing.
- Light switch testing.
- Button and pickup testing.
- Locked door progression testing.
- Gameplay map iteration.
- Overlay material testing.
- Debug interaction environments.

## Technical foundation

The project is built with Unreal Engine C++ and uses Blueprints for fast level setup and testing.

The main technical ideas are:

- A shared interactable interface for reusable interaction behavior.
- C++ interactable actors for doors, switches, buttons, and pickups.
- First-person line trace detection from the player character.
- Player-controller-owned UI for interaction prompts.
- Timeline-based door animation.
- Actor references for linked gameplay objects.
- Component tags for modular highlight setup.
- Overlay materials for proximity-based visual feedback.

## Project goal

The goal of this project is to build a reusable first-person interaction foundation for Unreal Engine projects.

Instead of being only a code sample, this project is structured as a small gameplay asset: a practical base for doors, switches, buttons, pickups, locked objects, visual feedback, and contextual interaction UI.

It is intended to be expanded over time with more interactable objects, better visual feedback, sound effects, animations, and more complex gameplay chains.

## Current status

This project is currently a work-in-progress interaction prototype.

Implemented systems are functional, but still subject to refactoring, polish, and expansion as new mechanics are added.
