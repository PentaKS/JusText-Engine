# JusText Engine
A simple CMD/Terminal Game engine with <a href="https://en.wikipedia.org/wiki/Entity_component_system"> ECS </a> implementation(learning purpose). 

https://github.com/user-attachments/assets/46d59f5a-8d63-43f6-ba66-5efece5dcffe

it uses only STL so is mostly cross-platform, because there is currently no metaprogramming in it and requires manual user input, see `ask_platform()` and `reset_cursor()` in `ECS/systems.hpp`

## Features
1. It uses string vector to create a 2D character grid in the memory before displaying any almost all objects can asscess this character grid via their `pixel_data` which consists `pixels` containing a `position` component and a `char_value` component.
2. You can create real Game Loops consisting of clearing, drawing, and displaying of the screen.
3. You can also maintain draw order since every frame is in the memory before displaying the later drawn Entities seem to be on top of others. like in test game's main menu `Text` is displayed after the `particles`.
4. With the power of <a href="https://en.wikipedia.org/wiki/Entity_component_system"> ECS </a> you can handle many objects at once. However since all the computations are on CPU you can't expect same performance on larger projects even the test game lags sometime (on a normal process priority).
5. you can make blocks and insert text in them along with it's positional parameters, infact All Entities are using `Blocks` as their shape.
6. The Screen is constrained to show only what's on the screen making it infinite line in many Graphics libraries.
7. You can directly import your ASCII Art into the game as vector of string as `inner_text` of the `Block` to use it as a Game asset (see `spwan_player()` in Game.hpp).

## Usage
* You can directly use it as a Graphics library with just a simple while loop
* While the test game is made using Game class (was following the references).
  one can freely use this simple ECS however they want.

## Capabilities and flaws
 Although there are still many flaws in this game engine and it lacks many functionalities like `Rotation`, `Scaling`, `drawing lines` etc. these capabilities might come later. Also the pointer logic is quite naive now. But this Engine is capable to create some intresting games. 


## References
1. The full course on ECS SFML by Dave <a href="https://youtube.com/playlist?list=PL_xRyXins848nDj2v-TJYahzvs-XW9sVV&si=P0DLmOT41bqnW5T8"> Dave Churchill</a> helped a lot with understanding graphics libraries and game engines.
2. <a href="https://cengizhanvarli.medium.com/iterator-invalidation-in-c-f9a0eced8dcf"> Iterator Invalidation </a> article on Medium helped in fixing certain memory related bugs.

## Example Game: Star Shooter
https://github.com/user-attachments/assets/bd1b5d63-f67e-43ce-9147-40abef4208c0
