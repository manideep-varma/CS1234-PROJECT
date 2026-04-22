#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdlib.h>

enum { STATE_MENU, STATE_PLAYING ,STATE_MENU_2, STATE_PLAYING_2,STATE_MENU_3,STATE_PLAYING_3};

typedef struct {
    SDL_Rect rect;
    int type;      // 0=Fire, 1=Water, 2=Light
    bool active;
    int speed;
} Projectile;

Projectile bullet = { {0, 0, 20, 10}, -1, false, 15 };

typedef struct enemies
{
    SDL_Rect enemyrect;
    int colour;
    int speed;
    bool active;
    int hitsRequired;
}enemy;
typedef struct platforms {
    SDL_Rect platrect;
    int speed;
    bool active;
} platforms;

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "Test",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1920, 1080,
        SDL_WINDOW_FULLSCREEN
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);


//  0 = Fire,  1 = Water,  2 = Light
int colorMatrix[3] = {0}; 

int selectedRow = -1; // Tracks current menu selection
int currentLevel = 1; // Track which level/round we are in

SDL_Color previewColor = {255, 255, 255, 255}; // Changes in menu
SDL_Color playerColor = {255, 255, 255, 255};  // Becomes white in game
int currentState = STATE_MENU;

// Player Color Attributes
// Default White
char* attributeName = "None";
    bool running = true;
    SDL_Event event;

    float velY = 0;
    bool isGrounded = false;
    bool gameOver = false;
    const float gravity = 0.8f;
    const float jumpPower = -20.0f;       // Up Arrow
    const float escapeJumpPower = -28.0f;

   
    int width; int height;
    SDL_GetWindowSize(window,&width,&height);
    int lanes[3];
    lanes[0]=height/6;
    lanes[1]=height/2;
    lanes[2]=5*height/6;
     int x = 100, y = lanes[2]+50; // Start on ground level
    enemy enemies[80];
    for (int i = 0; i < 80; i++) {
        enemies[i].active = false;
    }
    int spawnTimer = 0;
    int enemyToSpawn = 0;
    int nextSpawnGap = 30;
    int laneSpeeds[3] = {5, 8, 4};
    for(int i = 0; i < 80; i++) {
        int laneIdx = rand() % 3;
        enemies[i].enemyrect.x = width+ (rand() % 300); // Start at right edge
        enemies[i].enemyrect.y = lanes[laneIdx];
        enemies[i].enemyrect.w = 50;
        enemies[i].enemyrect.h = 50;
        enemies[i].colour = rand() % 3;
        enemies[i].speed = laneSpeeds[laneIdx]; // Set speed based on lane
        enemies[i].active = false; // Start inactive
        enemies[i].hitsRequired = 1; 
    }
    platforms platforms[60];
    for(int i = 0; i < 60; i++){

    int lane; 
    if(i%2==0) {
        lane =0;
    }else{
        lane =1;}// only top 2 lanes

    platforms[i].platrect.w = 100 + rand() % 100; // random size
    platforms[i].platrect.h = 10;

    platforms[i].platrect.x =  400 + i * 600; // spacing

    platforms[i].platrect.y = lanes[lane] + 50; // leg level
        if(lane==0){
    platforms[i].speed = 5;
        }else{
            platforms[i].speed = 3;
        }
}

int baseLevel = lanes[2] + 50;
bool jumpRequested = false;
bool escapeJumpRequested = false;

int smallJumpsLeft = 12;      // Total small jumps allowed
int enemiesDefeated = 0;      // Counter for progression
const int killsToAdvance = 4; // Level 2 requirement
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT){
                running = false;}
                if (event.type == SDL_KEYDOWN) {
    if (currentState == STATE_PLAYING || currentState == STATE_PLAYING_2 || currentState == STATE_PLAYING_3) { // Press 'Z' to shoot
        if (!bullet.active) {
        // Fire (0): Only works if colorMatrix[0] is unlocked
        if (event.key.keysym.sym == SDLK_f && colorMatrix[0] > 0) {
            bullet.active = true;
            bullet.type = 0;
        }
        // Water (1): Only works if colorMatrix[1] is unlocked
        else if (event.key.keysym.sym == SDLK_w && colorMatrix[1] > 0) {
            bullet.active = true;
            bullet.type = 1;
        }
        // Light (2): Only works if colorMatrix[2] is unlocked
        else if (event.key.keysym.sym == SDLK_l && colorMatrix[2] > 0) {
            bullet.active = true;
            bullet.type = 2;
        }

        if (bullet.active) {
            bullet.rect.x = x + 50;
            bullet.rect.y = y + 20;
        }
    }
    }
    
}

                if (currentState == STATE_MENU  && event.type == SDL_KEYDOWN) {
    // 1. Visual Selection (Changes the preview sprite color)
    if (event.key.keysym.sym == SDLK_f) { // Fire
        selectedRow = 0;
        previewColor = (SDL_Color){255, 0, 0, 255};
    }
    if (event.key.keysym.sym == SDLK_w) { // Water
        selectedRow = 1;
        previewColor = (SDL_Color){0, 0, 255, 255};
    }
    if (event.key.keysym.sym == SDLK_l) { // Light
        selectedRow = 2;
        previewColor = (SDL_Color){255, 255, 0, 255};
    }

    // 2. Press S to start game after selection of attribute 
    if (event.key.keysym.sym == SDLK_s && selectedRow != -1) {
        // increase the count of attribute chosen
        colorMatrix[selectedRow] += 1; 

        // RESET COLOUR OF PLAYER FOR GAMEPLAY
        playerColor = (SDL_Color){255, 255, 255, 255}; // Sprite becomes white
        
        // To make sure player starts on the ground
        y = baseLevel - 50; 
        velY = 0;
        isGrounded = true;
        
        currentState = STATE_PLAYING;
    }
}
 if (currentState == STATE_MENU_2  && event.type == SDL_KEYDOWN) {
    // 1. Visual Selection (Changes the preview sprite color)
    if (event.key.keysym.sym == SDLK_f) { // Fire
        selectedRow = 0;
        previewColor = (SDL_Color){255, 0, 0, 255};
    }
    if (event.key.keysym.sym == SDLK_w) { // Water
        selectedRow = 1;
        previewColor = (SDL_Color){0, 0, 255, 255};
    }
    if (event.key.keysym.sym == SDLK_l) { // Light
        selectedRow = 2;
        previewColor = (SDL_Color){255, 255, 0, 255};
    }

    // 2. Lock-in Selection and Start Game
    if (event.key.keysym.sym == SDLK_s && selectedRow != -1) {
        
        for(int i = 0; i < 60; i++) {
    // Reset the X position to the original spacing used in main()
    platforms[i].platrect.x = 400 + i * 600; 
    
    // Optional: Increase platform speed for higher levels
    if (currentState == STATE_MENU_2) {
        platforms[i].speed += 2; 
    }
}
        enemyToSpawn = 0;   // Starts the enemy array back at index 0
        spawnTimer = 0;     // Resets the clock for the first spawn
        nextSpawnGap = 30;  // Ensures the first enemy doesn't appear instantly
        if (colorMatrix[selectedRow] > 0) {
        // If same color is picked, increase total jumps by 10
        smallJumpsLeft = 22; 
        printf("Same attribute selected! Jumps increased to 22.\n");
    } else {
        // If new color is picked, just reset to standard 12
        smallJumpsLeft = 12;
    }
        // UPDATE THE MATRIX: Set the first column of the chosen row to 1
        colorMatrix[selectedRow] += 1; 
    for(int i = 0; i < 80; i++) {
            enemies[i].active = false;
            // 50% chance an enemy is Guarded (has an outline) in Level 2
            enemies[i].hitsRequired = (rand() % 2 == 0) ? 2 : 1;
            enemies[i].speed += 2; // Increase speed for Level 2
        }
        // RESET FOR GAMEPLAY
        playerColor = (SDL_Color){255, 255, 255, 255}; // Sprite becomes white
        
        // Ensure player starts on the ground
        y = baseLevel - 50; 
        velY = 0;
        isGrounded = true;
        
        currentState = STATE_PLAYING_2;
    }
}
if (currentState == STATE_MENU_3  && event.type == SDL_KEYDOWN) {
    // 1. Visual Selection (Changes the preview sprite color)
    if (event.key.keysym.sym == SDLK_f) { // Fire
        selectedRow = 0;
        previewColor = (SDL_Color){255, 0, 0, 255};
    }
    if (event.key.keysym.sym == SDLK_w) { // Water
        selectedRow = 1;
        previewColor = (SDL_Color){0, 0, 255, 255};
    }
    if (event.key.keysym.sym == SDLK_l) { // Light
        selectedRow = 2;
        previewColor = (SDL_Color){255, 255, 0, 255};
    }

    // 2. Lock-in Selection and Start Game
   if (currentState == STATE_MENU_3 && event.key.keysym.sym == SDLK_s && selectedRow != -1) {
    colorMatrix[selectedRow] += 1;

    // Reset Platforms: Remove them all
    for(int i = 0; i < 60; i++) platforms[i].active = false;

    // Boss Setup
    enemyToSpawn = 0;
    for(int i = 0; i < 80; i++) enemies[i].active = false;

    enemies[0].active = true;
    enemies[0].enemyrect = (SDL_Rect){ width - 400, height/2 - 100, 200, 200 };
    enemies[0].hitsRequired = 10; // 6 Lives
    enemies[0].colour = rand() % 3;
    enemies[0].speed = 3; 

    // Reset player to center
    x = 100; y = height/2;
    currentState = STATE_PLAYING_3;
}
}
                if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_UP) jumpRequested = true;
        if (event.key.keysym.sym == SDLK_SPACE) escapeJumpRequested = true;
    }
    // Inside STATE_PLAYING

        }
        if (currentState == STATE_MENU ) {
        // --- DRAW LEVEL X START SCREEN ---
        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderClear(renderer);

        // Draw preview square (Shows the Fire/Water/Light color)
        SDL_Rect previewRect = { width/2 - 50, height/2 - 50, 100, 100 };
        SDL_SetRenderDrawColor(renderer, previewColor.r, previewColor.g, previewColor.b, 255);
        SDL_RenderFillRect(renderer, &previewRect);

        SDL_RenderPresent(renderer);
    }
    if (currentState == STATE_MENU_2) {
    // 1. Drawing logic (Same as STATE_MENU)
    SDL_SetRenderDrawColor(renderer, 30, 30, 60, 255); // Slightly different bg to show it's Level 2
    SDL_RenderClear(renderer);
    SDL_Rect previewRect = { width/2 - 50, height/2 - 50, 100, 100 };
    SDL_SetRenderDrawColor(renderer, previewColor.r, previewColor.g, previewColor.b, 255);
    SDL_RenderFillRect(renderer, &previewRect);
    SDL_RenderPresent(renderer);
    }
    if (currentState == STATE_MENU_3) {
    // 1. Drawing logic (Same as STATE_MENU)
    SDL_SetRenderDrawColor(renderer, 30, 30, 90, 255); // Slightly different bg to show it's Level 2
    SDL_RenderClear(renderer);
    SDL_Rect previewRect = { width/2 - 50, height/2 - 50, 100, 100 };
    SDL_SetRenderDrawColor(renderer, previewColor.r, previewColor.g, previewColor.b, 255);
    SDL_RenderFillRect(renderer, &previewRect);
    SDL_RenderPresent(renderer);
    }
      if(currentState == STATE_PLAYING) { 
       const Uint8* keys = SDL_GetKeyboardState(NULL);
    if (keys[SDL_SCANCODE_LEFT]) x -= 12;
    if (keys[SDL_SCANCODE_RIGHT]) x += 12;
    if (keys[SDL_SCANCODE_UP] && isGrounded && smallJumpsLeft > 0) {
        velY = jumpPower;
        isGrounded = false;
        smallJumpsLeft--; // Consume one small jump
    }
    if (keys[SDL_SCANCODE_SPACE] && isGrounded ) {
        
            velY = escapeJumpPower;
            isGrounded = false;
            
        
    }
    velY += gravity;
    y += (int)velY;
    isGrounded = false;
if (y + 50 >= baseLevel) {
    y = baseLevel - 50;
    velY = 0;
    isGrounded = true;
}
      
        SDL_Rect player = {x, y, 50, 50};

       
        spawnTimer++;
        if (enemyToSpawn < 80 && spawnTimer >= nextSpawnGap) {
        enemies[enemyToSpawn].active = true;
        enemyToSpawn++;
    
        spawnTimer = 0;
        nextSpawnGap = (rand() % 120) + 30; 
    }
    
    for(int i = 0; i < 80; i++) {
        if(enemies[i].active) {
            // Move based on lane speed
            enemies[i].enemyrect.x -= enemies[i].speed;  
            if (SDL_HasIntersection(&player, &enemies[i].enemyrect)) {
                gameOver = true;
            }
            
            

            // Recycling logic:
            
        }
    }
for(int i = 0; i < 60; i++){

    platforms[i].platrect.x -= platforms[i].speed;
   
    if (SDL_HasIntersection(&player, &platforms[i].platrect)) {
            // Landing on top
            if (velY > 0) { 
        // Snap feet to platform top
        y = platforms[i].platrect.y - 50; 
        velY = 0;
        isGrounded = true;
        x -= platforms[i].speed;// Stick to moving platform
    } 
    if (!keys[SDL_SCANCODE_RIGHT] && !keys[SDL_SCANCODE_LEFT]) {
            x -= platforms[i].speed; 
        }
    // Check if we are JUMPING into the bottom of a platform
    else if (velY < 0 && (y + 10) > platforms[i].platrect.y) {
        y = platforms[i].platrect.y + platforms[i].platrect.h; 
        velY = 2; // Bounce down gently
    }
    
        }
}
bool platformOnScreen = false;
for(int i = 0; i < 60; i++) {
    if (platforms[i].platrect.x + platforms[i].platrect.w > 0) {
        platformOnScreen = true;
        break;
    }
}

// If all 20 platforms passed and the player hasn't met the kill quota
if (!platformOnScreen && enemiesDefeated < killsToAdvance) {
    printf("Ran out of platforms! Game Over.\n");
    gameOver = true;
}
if (bullet.active) {
    bullet.rect.x += bullet.speed;

    // Remove if it goes off-screen
    if (bullet.rect.x > width) bullet.active = false;

    // Check collision with all enemies
    for (int i = 0; i < 80; i++) {
        if (enemies[i].active && SDL_HasIntersection(&bullet.rect, &enemies[i].enemyrect)) {
            
            bool enemyDied = false;

            // Combat Rules:
            // Fire (0) > Light (2)
            if (bullet.type == 0 && enemies[i].colour == 1) enemyDied = true;
            // Water (1) > Fire (0)
            else if (bullet.type == 1 && enemies[i].colour == 0) enemyDied = true;
            // Light (2) > Water (1)
            else if (bullet.type == 2 && enemies[i].colour == 2) enemyDied = true;

            if (enemyDied) {
                enemies[i].active = false;
        bullet.active = false;
        enemiesDefeated++;

        if (enemiesDefeated >= killsToAdvance) {
            printf("Level Clear! Transitioning...\n");
            currentState = STATE_MENU_2; // Reset to menu for Level 2
            enemiesDefeated = 0;
            smallJumpsLeft = 12; // Refresh jumps for the next challenge
        }
            } else {
                bullet.active = false;      // Only bullet disappears (wrong element)
            }
            break; 
        }
    }
}
if (x < -100 || x > width +100 ) {
    gameOver = true;
}
if (y + 50 >= baseLevel) {
    y = baseLevel - 50;
    velY = 0;
    isGrounded = true;
}
    if (gameOver) {
        running = false;
        printf("Game Over!\n");
    }
SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Draw Platforms
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    for(int i = 0; i < 20; i++) SDL_RenderFillRect(renderer, &platforms[i].platrect);

    // Draw Enemies
    for(int i = 0; i < 80; i++) {
        if(enemies[i].active) {
            if(enemies[i].colour==0) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            else if(enemies[i].colour==1) SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
            else if(enemies[i].colour==2) SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
            SDL_RenderFillRect(renderer, &enemies[i].enemyrect);
        }
    }
if (bullet.active) {
    if (bullet.type == 0) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);      // Red
    else if (bullet.type == 1) SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // Blue
    else if (bullet.type == 2) SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // Yellow
    
    SDL_RenderFillRect(renderer, &bullet.rect);
}
// Near the end of your DRAWING section
SDL_SetRenderDrawColor(renderer, 0, 255, 100, 255); // Teal/Green
for(int i = 0; i < smallJumpsLeft; i++) {
    SDL_Rect jumpIndicator = { 20 + (i * 12), 20, 8, 20 };
    SDL_RenderFillRect(renderer, &jumpIndicator);
}
SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
for(int i = 0; i < (killsToAdvance - enemiesDefeated); i++) {
    // This will show how many more enemies you MUST kill to win
    SDL_Rect killIndicator = { 20 + (i * 15), 50, 10, 10 };
    SDL_RenderFillRect(renderer, &killIndicator);
}
    // Draw Player
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &player);
    SDL_RenderPresent(renderer);
        SDL_Delay(16);

    }
    if(currentState == STATE_PLAYING_2) { 
       const Uint8* keys = SDL_GetKeyboardState(NULL);
    if (keys[SDL_SCANCODE_LEFT]) x -= 12;
    if (keys[SDL_SCANCODE_RIGHT]) x += 12;
    if (keys[SDL_SCANCODE_UP] && isGrounded && smallJumpsLeft > 0) {
        velY = jumpPower;
        isGrounded = false;
        smallJumpsLeft--; // Consume one small jump
    }
    if (keys[SDL_SCANCODE_SPACE] && isGrounded ) {
        
            velY = escapeJumpPower;
            isGrounded = false;
            
        
    }
    velY += gravity;
    y += (int)velY;
    isGrounded = false;
if (y + 50 >= baseLevel) {
    y = baseLevel - 50;
    velY = 0;
    isGrounded = true;
}
      
        SDL_Rect player = {x, y, 50, 50};

       
        spawnTimer++;
        if (enemyToSpawn < 80 && spawnTimer >= nextSpawnGap) {
        enemies[enemyToSpawn].active = true;
    
    // ADD THIS LINE: Move the enemy to the right edge so it "appears" normally
    enemies[enemyToSpawn].enemyrect.x = width + (rand() % 300); 
    
    enemyToSpawn++;
    spawnTimer = 0;
    nextSpawnGap = (rand() % 120) + 30; 
    }
    
    for(int i = 0; i < 80; i++) {
        if(enemies[i].active) {
            // Move based on lane speed
            enemies[i].enemyrect.x -= enemies[i].speed;  
            if (SDL_HasIntersection(&player, &enemies[i].enemyrect)) {
                gameOver = true;
            }
            
            

            // Recycling logic:
            
        }
    }
for(int i = 0; i < 60; i++){

    platforms[i].platrect.x -= platforms[i].speed;
   
    if (SDL_HasIntersection(&player, &platforms[i].platrect)) {
            // Landing on top
            if (velY > 0) { 
        // Snap feet to platform top
        y = platforms[i].platrect.y - 50; 
        velY = 0;
        isGrounded = true;
        x -= platforms[i].speed;// Stick to moving platform
    } 
    if (!keys[SDL_SCANCODE_RIGHT] && !keys[SDL_SCANCODE_LEFT]) {
            x -= platforms[i].speed; 
        }
    // Check if we are JUMPING into the bottom of a platform
    else if (velY < 0 && (y + 10) > platforms[i].platrect.y) {
        y = platforms[i].platrect.y + platforms[i].platrect.h; 
        velY = 2; // Bounce down gently
    }
    
        }
}
bool platformOnScreen = false;
for(int i = 0; i < 60; i++) {
    if (platforms[i].platrect.x + platforms[i].platrect.w > 0) {
        platformOnScreen = true;
        break;
    }
}

// If all 20 platforms passed and the player hasn't met the kill quota
if (!platformOnScreen && enemiesDefeated < killsToAdvance) {
    printf("Ran out of platforms! Game Over.\n");
    gameOver = true;
}
if (bullet.active) {
    bullet.rect.x += bullet.speed;

    // Remove if it goes off-screen
    if (bullet.rect.x > width) bullet.active = false;

    // Check collision with all enemies
    for (int i = 0; i < 80; i++) {
        if (enemies[i].active && SDL_HasIntersection(&bullet.rect, &enemies[i].enemyrect)) {
            
            bool enemyDied = false;

            // Combat Rules:
            // Fire (0) > Light (2)
            if (bullet.type == 0 && enemies[i].colour == 1) enemyDied = true;
            // Water (1) > Fire (0)
            else if (bullet.type == 1 && enemies[i].colour == 0) enemyDied = true;
            // Light (2) > Water (1)
            else if (bullet.type == 2 && enemies[i].colour == 2) enemyDied = true;

            if (enemyDied) {
               enemies[i].hitsRequired--; // Reduce health
        bullet.active = false;
       if (enemies[i].hitsRequired <= 0) {
        enemies[i].active = false; // Only die when hits reach 0
        enemiesDefeated++;

        if (enemiesDefeated >= killsToAdvance) {
            printf("Level Clear! Transitioning...\n");
            currentState = STATE_MENU_3; // Reset to menu for Level 2
            enemiesDefeated = 0;
            smallJumpsLeft = 12; // Refresh jumps for the next challenge
        }
         }
            } else {
                bullet.active = false;      // Only bullet disappears (wrong element)
            }
            break; 
        }
    }
}
if (x < -100 || x > width +100 ) {
    gameOver = true;
}
if (y + 50 >= baseLevel) {
    y = baseLevel - 50;
    velY = 0;
    isGrounded = true;
}
    if (gameOver) {
        running = false;
        printf("Game Over!\n");
    }
SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Draw Platforms
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    for(int i = 0; i < 60; i++) SDL_RenderFillRect(renderer, &platforms[i].platrect);

    // Draw Enemies
    for(int i = 0; i < 80; i++) {
        if(enemies[i].active) {
            if(enemies[i].colour==0) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            else if(enemies[i].colour==1) SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
            else if(enemies[i].colour==2) SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
            SDL_RenderFillRect(renderer, &enemies[i].enemyrect);
            if (enemies[i].hitsRequired > 1) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // White outline
        SDL_RenderDrawRect(renderer, &enemies[i].enemyrect); 
    }
        }
    }
if (bullet.active) {
    if (bullet.type == 0) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);      // Red
    else if (bullet.type == 1) SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // Blue
    else if (bullet.type == 2) SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // Yellow
    
    SDL_RenderFillRect(renderer, &bullet.rect);
}
// Near the end of your DRAWING section
SDL_SetRenderDrawColor(renderer, 0, 255, 100, 255); // Teal/Green
for(int i = 0; i < smallJumpsLeft; i++) {
    SDL_Rect jumpIndicator = { 20 + (i * 12), 20, 8, 20 };
    SDL_RenderFillRect(renderer, &jumpIndicator);
}
SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
for(int i = 0; i < (killsToAdvance - enemiesDefeated); i++) {
    // This will show how many more enemies you MUST kill to win
    SDL_Rect killIndicator = { 20 + (i * 15), 50, 10, 10 };
    SDL_RenderFillRect(renderer, &killIndicator);
}
    // Draw Player
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &player);
    SDL_RenderPresent(renderer);
        SDL_Delay(16);

    }
    if(currentState == STATE_PLAYING_3) {
    const Uint8* keys = SDL_GetKeyboardState(NULL);
    int moveSpeed = 12;

    // 1. 2D MOVEMENT
    if (keys[SDL_SCANCODE_LEFT] && x > 0) x -= moveSpeed;
    if (keys[SDL_SCANCODE_RIGHT] && x < width - 50) x += moveSpeed;
    if (keys[SDL_SCANCODE_UP]) y -= moveSpeed; 
    if (keys[SDL_SCANCODE_DOWN] && y < height - 150) y += moveSpeed; 

    // --- REFINED LIGHT ASCENSION LOGIC ---
    SDL_Rect playerRect = {x, y, 50, 50};
    SDL_Rect topBoundary = {0, 0, width, 100};
    static int boundaryHits = 0;
    static bool canTriggerBoundary = true;
    static int hitFlashTimer = 0; // For visual feedback

    if (SDL_HasIntersection(&playerRect, &topBoundary)) {
        if (colorMatrix[2] == 3) {
            if (canTriggerBoundary) {
                boundaryHits++;
                canTriggerBoundary = false;
                hitFlashTimer = 10; // Trigger a 10-frame visual "flash"

                if (boundaryHits >= 3) {
                    printf("LIGHT ASCENSION! YOU WIN!\n");
                    running = false;
                } else {
                    // DECREASED BREADTH: Snap to a specific y-coord 
                    // and freeze the player slightly so they see the hit
                    y = 250; 
                }
            }
        } else {
            y = 100; // Normal collision
        }
    } else {
        // Reset when the player moves away from the ceiling
        if (y > 150) canTriggerBoundary = true; 
    }

    // --- BOSS COLOR CHANGE & HORDE SPAWN ---
    static int colorTimer = 0;
    colorTimer++;
    
    // Spawn horde shortly before the boss changes color
    // --- DYNAMIC HORDE SPAWNING ---
if (colorTimer == 120) {
    int startY = 110;        // Just below the ceiling
    int endY = height - 160; // Just above the ground
    
    // Spawn a group of 12 enemies per wave
    for(int i = 1; i <= 12; i++) {
        int enemyIndex = -1;
        
        // Find the next available inactive slot (starting from index 1)
        for(int j = 1; j < 40; j++) {
            if(!enemies[j].active) {
                enemyIndex = j;
                break;
            }
        }

        // Calculate the Boss's center point for a better visual origin
int bossCenterX = enemies[0].enemyrect.x + (enemies[0].enemyrect.w / 2);
int bossCenterY = enemies[0].enemyrect.y + (enemies[0].enemyrect.h / 2);

if (enemyIndex != -1) {
    enemies[enemyIndex].active = true;
    enemies[enemyIndex].colour = enemies[0].colour;
    
    int size = 30 + (rand() % 20); // Slightly smaller for a "projectile" feel
    
    // X and Y COORDINATES:
    // We start them at the boss's center with a small random offset (-30 to +30)
    // so they don't look like they are spawning from a single pixel.
    enemies[enemyIndex].enemyrect = (SDL_Rect){ 
        bossCenterX + (rand() % 100 - 30), 
        bossCenterY + (rand() % 100 - 30), 
        size, 
        size 
    };
    
    // DIFFERENT SPEEDS:
    // Give them a wider range of speeds so the "burst" spreads out naturally as it moves.
    enemies[enemyIndex].speed = 6 + (rand() % 10); 
}
            // UNIQUE SPEEDS: Give each enemy a slightly different speed
            
    }
    // Increment timer to prevent multiple spawns in one frame
    colorTimer++; 
}

// Increase the wave frequency slightly (e.g., reset every 300 frames)
if (colorTimer > 300) { 
    enemies[0].colour = rand() % 3;
    colorTimer = 0;
}
// --- ENEMY MOVEMENT & PLAYER DAMAGE ---
for(int i = 0; i < 80; i++) {
    if(enemies[i].active) {
        // Boss (index 0) stays in place or moves slowly, 
        // but horde (index 1-14) must move left to attack
        if (i > 0) {
            enemies[i].enemyrect.x -= enemies[i].speed; 
        }

        // Check if player touches the Boss OR the Horde
        if (SDL_HasIntersection(&playerRect, &enemies[i].enemyrect)) {
            printf("Touched the enemy! Game Over.\n");
            gameOver = true;
            running = false;
        }

        // Cleanup: Deactivate horde enemies if they go off-screen
        if (i > 0 && enemies[i].enemyrect.x < -50) {
            enemies[i].active = false;
        }
    }
}
    // --- COMBAT COLLISIONS (10 HITS TO WIN) ---
    if (bullet.active) {
        bullet.rect.x += bullet.speed;
        if (bullet.rect.x > width) bullet.active = false;

        for (int i = 0; i < 80; i++) {
            if (enemies[i].active && SDL_HasIntersection(&bullet.rect, &enemies[i].enemyrect)) {
                bool correctHit = false;
                // Opposing Attribute logic
                if (bullet.type == 0 && enemies[i].colour == 1) correctHit = true;
                else if (bullet.type == 1 && enemies[i].colour == 0) correctHit = true;
                else if (bullet.type == 2 && enemies[i].colour == 2) correctHit = true;

                if (correctHit) {
                    if (i == 0) {
                        enemies[0].hitsRequired--;
                        if (enemies[0].hitsRequired <= 0) running = false;
                    } else {
                        enemies[i].active = false;
                    }
                }
                bullet.active = false;
                break;
            }
        }
    }

    // --- RENDERING WITH HIT RECOGNITION ---
    // If we just hit the boundary with Light, flash white briefly
    if (hitFlashTimer > 0) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        hitFlashTimer--;
    } else {
        // Standard Boss Color Tinting
        if(enemies[0].colour == 0) SDL_SetRenderDrawColor(renderer, 50, 0, 0, 255);      
        else if(enemies[0].colour == 1) SDL_SetRenderDrawColor(renderer, 50, 50, 0, 255); 
        else if(enemies[0].colour == 2) SDL_SetRenderDrawColor(renderer, 0, 0, 50, 255); 
    }
    SDL_RenderClear(renderer);

    // Draw Arena Boundaries
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_Rect ceiling = {0, 0, width, 100};
    SDL_Rect ground = {0, height - 100, width, 100};
    SDL_RenderFillRect(renderer, &ceiling);
    SDL_RenderFillRect(renderer, &ground);

    // Draw Enemies & Boss
    for(int i = 0; i < 80; i++) {
        if(enemies[i].active) {
            if(enemies[i].colour == 0) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            else if(enemies[i].colour == 1) SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
            else if(enemies[i].colour == 2) SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
            SDL_RenderFillRect(renderer, &enemies[i].enemyrect);
        }
    }
// --- DRAW THE BULLET  ---
if (bullet.active) {
    if (bullet.type == 0) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);      // Red (Fire)
    else if (bullet.type == 1) SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // Blue (Water)
    else if (bullet.type == 2) SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // Yellow (Light)
    
    SDL_RenderFillRect(renderer, &bullet.rect);
}
    // Draw Player and Boss HP Bar
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &playerRect);
    
    SDL_Rect hpBar = { width/2 - 250, 40, enemies[0].hitsRequired * 50, 20 };
    SDL_SetRenderDrawColor(renderer, 0, 255, 100, 255);
    SDL_RenderFillRect(renderer, &hpBar);

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
}
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
