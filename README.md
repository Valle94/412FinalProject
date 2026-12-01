# 412FinalProject - Lab10

## Architecture Diagram:

<img width="1853" height="821" alt="Screenshot 2026-12-01 072033" src="https://github.com/user-attachments/assets/f77b9bec-36a7-48e9-9d28-7cc95427967d" />

This diagram shows off the primary behavior tree for the enemy AI. It reads from left to right, but defaults to the right when further left options are unavailable. It begins by setting the enemy's own start location, and if applicable, patrol location. By default on the left, they will either stand at their start location or move between start and patrol locations. If any of the other interactions are interrupted or finish, then it reverts to this behavior. 

If at any point the enemy gains line of sight (LOS) to the player, they will begin moving toward them until within an adjustable combat range. Once in range, they will begin a loop that involves shooting the player, waiting, and clearing the player location. This begins the move toward player behavior again, but it will automatically progress back to shooting if they haven't moved out of range. 

If the player ever does move out of range, the enemy will reference the last known place they saw the player and attempt to move there. This is the investigation loop, and once it completes either they will have regained LOS and begin shooting the player again, or they won't, in which case they will default back to the starting behavior by returning to their start position. 

# 412FinalProject - Lab09

## Architecture Diagram:

<img width="1506" height="1866" alt="DamageArchitectureDiagram" src="https://github.com/user-attachments/assets/e0aac13a-e5b3-4bc2-b1c6-63d92f53ec58" />

If I were to add a destructible crate, the entire system would function as is. However, the crate would need its own actor component to handle health and receiving damage. The weapon would not need to be modified in any way because all it does is check against the target and use a generic 'ApplyDamage' to the target. The crate would then need a listener attached to know when it is being damaged and call the associated 'TakeDamage' function built into it. 

## Independent Improvement

For this lab I created a simple ammunition system attached to the weapon. It incorporates a maximum ammo and a reload function which refills it to max. I chose to add these systems to the gun itself to allow for object independent behavior. For example, if we were to implement a different type a gun, we would just have to clone the blueprint and assign different values. Then, if the player switched between them, each would have its own internal ammo state. 

# 412FinalProject - Lab08

## Architecture Diagram:
<img width="2196" height="2016" alt="AnimationDiagram" src="https://github.com/user-attachments/assets/6b696f72-303a-47ae-8d30-9f3553b03fcc" />

Gameplay owns state data (velocity, flags like bIsJumping, combat status) and only sets variables—it never decides which animation plays. Animation (AnimBP's EventGraph + AnimGraph) reads those variables and decides the pose: the EventGraph processes data, the State Machine picks the major state, and Blend Spaces blend locomotion. Directly calling animations from many gameplay functions creates coupling because transition rules, interruption priorities, and blending get scattered across business logic instead of living in one place—making conflicts likely and changes expensive. The fix: gameplay writes variables, AnimBP reads them and drives everything, so animation changes stay contained in AnimBP.


## Animation Responsibilities
In UE5, animation responsibilities are split into three distinct layers: Gameplay Logic generates raw data (speed, direction, state flags); Animation Blueprint's Event Graph reads and processes that data into variables; and the AnimGraph (using State Machines and Blend Spaces) consumes those variables to compute the final pose.

Gameplay Logic owns the truth. It calculates values like velocity or whether the character is falling, exposing them as variables. The State Machine lives inside the AnimGraph. It reads boolean/enum variables to decide which state (e.g., Idle, Run, Jump) the character should be in, handling transitions between them. The Blend Space is an asset that takes continuous input values (like speed and direction) and blends multiple animations together smoothly so the character doesn't snap between poses.

## Independent Improvement
For this lab I implemented an additive aim/upper-body layer that allows the player to aim independently of their movement direction. Additionally, there is a complete blend space for every combination of idle/walk/run in the eight possible 2-axis directions. Having access to a controller would provide even more granularity in possible animations. 
