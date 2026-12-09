# 417FinalProject - Shooter Game Demo by Max Valle | CITA 417, Fall 2026

This game demo is a single-level tactical shooter built in Unreal Engine 5. The player controls a fully animated character that can run, shoot, and launch a grenade. The primary gameplay loop requires the player to defeat all the enemies in the level and then reach the final end zone to 'escape.' 

Game Build Download: https://drive.google.com/file/d/1cotxxK2qcJAZWW2Lu9-C64NuZeHU94ID/view?usp=sharing

## Controls and How to Play
The controls are WASD to move, Space to jump, LMB to shoot the gun, RMB to launch the grenade, and R to reload. Be warned that reloading only restocks the gun's ammo, not the grenades. You only get three of those for the whole level. To play the game, navigate to the link above to download a zip file containing the game's .exe file. Unpack the game onto your PC and run the .exe to launch the game. 

## Common Lab Foundations
The basis of this project comes from three labs each focused on specific game systems in Unreal Engine. These labs are themselves based on the Shooter Sam UE5 tutorial series from GameDev.tv. A complete overview of each lab can be found in below in this ReadMe file. In short, Lab08 was focused on building a fully animated character, Lab09 implemented a basic shooting, health, and damage system, and Lab10 introduced us to enemy AI behavior using behavior trees. 

## Final Project Extensions
1. Gameplay System - Grenade Launcher
As my first extension, I added a grenade launcher to the gun system. Unlike the gun which fires using a line trace and hits instantly, the grenade launcher fires a projectile actor with its own logic attached. When the grenade collides with a target or surface, it creates a sphere trace to apply damage in a radius as well as spawns a corresponding visual effect. As a warning, because the grenade explodes in an area it can hit the player if they shoot it too close to themselves, giving the grenade a small element of realism. This system is modular such that you could create any type of projectile actor with different properties and launch it from the gun the same way.

2. Progression System - Gameplay Loop
For my second extension, I built a complete gameplay loop and encounter manager. The level contains 10 enemies, some of which are stationary and some of which patrol between two fixed points. This patrolling behavior was also added by me. The goal is to defeat these enemies and reach the end zone without dying. This system utilizes the AI behavior trees to give the player an advantage despite being in a 1v10 scenario: the player can outrun the enemies, and they have a maximum firing distance. Knowing this, the player can evade and shoot the enemies from range while they try to catch the player.

3. Player Experience/Polish
My final extension was to create an immersive and usable gameplay experience, not just a tech demo. To do this I implemented HUD elements for the player health and ammunition, multiple visual and audio effects, and a complete menu system. The game opens to the main menu, and upon either dying or game completion, opens a separate menu prompting the player to restart, return to main, or quit.

## Architecture Diagram
This architecture diagram shows the basic flow of all the essential systems involved in driving this demo. 

<img width="642" height="442" alt="Basic Architecture Diagram" src="https://github.com/user-attachments/assets/fe64bea3-4927-4c40-be92-b8117f2a18b3" />

## Demonstration
The following is a link to a short video demonstrating the this project: https://drive.google.com/file/d/100x8TdRdgoxSKVjz6pV2GHihl-Momj6z/view?usp=sharing

## Technical Decisions and Tradeoffs
The two big technical decisions I made were in the implementation of the grenade launcher and encounter manager. In the same way that the gun is a modular actor with functions called by the player controller, I wanted to make the grenade launcher similarly modular to allow for different projectiles or behaviors. For example, one could easily create a different projectile blueprint that instead of dealing damage it disables the AI behavior tree, effectively stunning the target. 

Another problem is that the grenade doesn't always impact objects like you would expect; it occasionally shoots through walls instead of exploding on impact. I suspect this actually has nothing to do with my grenade but rather how the collisions of the environment assets are configured, but as they aren't mine I didn't dig too deeply to try and solve that issue. 

In the encounter manager, I also wanted to make this modular to allow for east level design and iteration. When placed in the scene, it automatically detects the player character, placed enemies, and the end zone in BeginPlay. This means that if you have a large level with many enemies, you don't need to spend time connecting each of them in the editor. You just place them in the world and the encounter manager detects and handles them all for the designer. 

## Known Issues and Unfinished Items
I don't know of a ton of issues, though I wasn't able to do as extensive testing as I would have liked. Though not a bug, one thing I didn't implement is a user-controlled in-game menu. This means that the player can't pause the game, and if they want to retry, return to the main menu, or quit, they first have to either complete the level or die. 

As a personal project, I'm interested in attempting to teach a reinforcement learning agent to play my game. I've done something similar in Unity, but have never tried using UE5s "Learning Agents" package. 

## Other Credits
Lab 08-10 Tutorial Series: https://gamedev.tv/courses/unreal-c-dev (specifically ShooterSam)  
Character Model: https://www.fab.com/listings/17e0840f-8651-4933-bd6d-211a34b1dd17  
Environment: https://www.fab.com/listings/8224e77b-a274-4426-b073-977f47224ed8  
Grenade Particles: https://www.fab.com/listings/d0fe50c4-6ebe-40d5-b78a-56960832f49e  

## Playable Links and Video
Game Build Download: https://drive.google.com/file/d/1cotxxK2qcJAZWW2Lu9-C64NuZeHU94ID/view?usp=sharing  
Demo Video: https://drive.google.com/file/d/100x8TdRdgoxSKVjz6pV2GHihl-Momj6z/view?usp=sharing

***
***

# 417FinalProject - Lab10 (December 2, 2026)

## Architecture Diagram:

<img width="1853" height="821" alt="Screenshot 2026-12-01 072033" src="https://github.com/user-attachments/assets/f77b9bec-36a7-48e9-9d28-7cc95427967d" />

This diagram shows off the primary behavior tree for the enemy AI. It reads from left to right, but defaults to the right when further left options are unavailable. It begins by setting the enemy's own start location, and if applicable, patrol location. By default on the left, they will either stand at their start location or move between start and patrol locations. If any of the other interactions are interrupted or finish, then it reverts to this behavior. 

If at any point the enemy gains line of sight (LOS) to the player, they will begin moving toward them until within an adjustable combat range. Once in range, they will begin a loop that involves shooting the player, waiting, and clearing the player location. This begins the move toward player behavior again, but it will automatically progress back to shooting if they haven't moved out of range. 

If the player ever does move out of range, the enemy will reference the last known place they saw the player and attempt to move there. This is the investigation loop, and once it completes either they will have regained LOS and begin shooting the player again, or they won't, in which case they will default back to the starting behavior by returning to their start position. 

***
***

# 417FinalProject - Lab09 (November 25, 2026)

## Architecture Diagram:

<img width="1506" height="1866" alt="DamageArchitectureDiagram" src="https://github.com/user-attachments/assets/e0aac13a-e5b3-4bc2-b1c6-63d92f53ec58" />

If I were to add a destructible crate, the entire system would function as is. However, the crate would need its own actor component to handle health and receiving damage. The weapon would not need to be modified in any way because all it does is check against the target and use a generic 'ApplyDamage' to the target. The crate would then need a listener attached to know when it is being damaged and call the associated 'TakeDamage' function built into it. 

## Independent Improvement

For this lab I created a simple ammunition system attached to the weapon. It incorporates a maximum ammo and a reload function which refills it to max. I chose to add these systems to the gun itself to allow for object independent behavior. For example, if we were to implement a different type a gun, we would just have to clone the blueprint and assign different values. Then, if the player switched between them, each would have its own internal ammo state. 

***
***

# 417FinalProject - Lab08 (November 24, 2026)

## Architecture Diagram:
<img width="2196" height="2016" alt="AnimationDiagram" src="https://github.com/user-attachments/assets/6b696f72-303a-47ae-8d30-9f3553b03fcc" />

Gameplay owns state data (velocity, flags like bIsJumping, combat status) and only sets variables—it never decides which animation plays. Animation (AnimBP's EventGraph + AnimGraph) reads those variables and decides the pose: the EventGraph processes data, the State Machine picks the major state, and Blend Spaces blend locomotion. Directly calling animations from many gameplay functions creates coupling because transition rules, interruption priorities, and blending get scattered across business logic instead of living in one place—making conflicts likely and changes expensive. The fix: gameplay writes variables, AnimBP reads them and drives everything, so animation changes stay contained in AnimBP.


## Animation Responsibilities
In UE5, animation responsibilities are split into three distinct layers: Gameplay Logic generates raw data (speed, direction, state flags); Animation Blueprint's Event Graph reads and processes that data into variables; and the AnimGraph (using State Machines and Blend Spaces) consumes those variables to compute the final pose.

Gameplay Logic owns the truth. It calculates values like velocity or whether the character is falling, exposing them as variables. The State Machine lives inside the AnimGraph. It reads boolean/enum variables to decide which state (e.g., Idle, Run, Jump) the character should be in, handling transitions between them. The Blend Space is an asset that takes continuous input values (like speed and direction) and blends multiple animations together smoothly so the character doesn't snap between poses.

## Independent Improvement
For this lab I implemented an additive aim/upper-body layer that allows the player to aim independently of their movement direction. Additionally, there is a complete blend space for every combination of idle/walk/run in the eight possible 2-axis directions. Having access to a controller would provide even more granularity in possible animations. 
