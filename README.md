# CS1234-PROJECT
This is a game made using SDL library.
Compilation commands and required libraries:
the code is in project.c
***To compile and run this project, you must have the **SDL2** development library installed.

//On Ubuntu/Linux (The DCF Environment):
sudo apt-get update
sudo apt-get install libsdl2-dev build-essential

On macOS:(can be installed via homebrew)
brew install sdl2

Command to run the program:
//make run

Elemental Survival (SDL2)
A fast-paced, side-scrolling survival game written in C. Players must navigate moving platforms and use elemental projectiles (Fire, Water, Light) to defeat enemies and a final boss.

Features
Three Game States: Transition from a basic menu to intense platforming levels and a final Boss Horde.

Elemental Combat: Choose and switch between Fire, Water, and Light attributes to match enemy weaknesses.

Platforming Mechanics: Manage a limited number of "Small Jumps" and use "Escape Jumps" to survive high-speed platforming.

Boss Fight: A dynamic Level 3 featuring an elemental boss and wave-based horde spawning.



//initially you have to choose Fire attribute - press F key or
                              Water attribute- press W key or
                              Light attribute - press L key

After choosing the attribute PRESS   S KEY SO THAT FIRST LEVEL STARTS

IN THE FIRST LEVEL:
You can use right ARROW KEY to move  right 
LEFT ARROW key to move left.
You can use UP ARROW for a small jump to escape from enemies (the coloured boxes coming from right to left).
You can use SPACE key for bigger jump to jump onto platforms 

MAIN THEME:
WATER > FIRE
LIGHT >WATER
FIRE > LIGHT

SUPPOSE YOU CHOSE FIRE ATTRIBUTE in FIRST ROUND YOU CAN SHOOT the enemies by pressing the F KEY
*if you press F a bullet comes and can only kill yellow enemies 
Similar logic for other attributes.
*IF YOU MOVE OUT OF THE SCREEN (EXTREME RIGHT OR LEFT) YOU LOOSE !!
*IF YOU GET TOUCHED BY THE ENEMIES YOU LOOSE!!
*As time progress the enemies will decrease and you will be left alone in the darkness for eternity ,then also you will loose!!(the top platforms will disappear first later the middle one and then you will loose)

*To win the game you have to kill 4 enemies before you go into darkness or get hit by enemies
The red bars represent number of enemies to be killed.

*The small jumps (arrow keys) are limited shown by the green bars.

***after level cleared you have to choose a second attribute by pressing F or L or W key and then press 

   "S key"     to start the second round .

SECOND LEVEL:
Almost similar but if the enemies have a white boundary surrounding them you need to hit them twice to kill them.
if you choose the same attribute again the no of small jumps (green bars) increases otherwise

if you choose a different attrinute from last time you can shoot by using both keys but one at atime
Ex: you chose Light in first round and Fire in Second round then you can use L key for light bullet and F key for fire bullet.

in this level of also you have to kill 4 enemies to go to next level.
all the other things from level one applies here also.

AFTER level two choose a third attribute ( choosing same as before) and then move to level 3

***IN LEVEL THREE YOU CAN MOVE IN ALL FOUR DIRECTIONS BY USING ALL THE FOUR ARROW KEYS.
There won't be any jump mechanics and the goal is to defeat the attribute changing demonlord.
The final boss changes his attribute and releases a horde of enemies so think accordingly and shoot him 10 times to win the game .

*there is a green bar which decreases as yoy keep shooting .

*shoot according to the attribute hierarchy as shown before then only enemies will die.

*****ONE LOOPHOLE:
The upper barrier in LEVEL 3 is DUE to the force of DARKNESS !! THINK About this and a specific attribute will help you win by bumping into the barrier three times to win the game effortlessly.
and then the game is over !!!!!
























                      



























