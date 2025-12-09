#include "view_no_internet.h"
#include "user_info.h"
#include "esp_timer.h"
#include <cstdlib>
#include <ctime>

// Sprite du dinosaure Chrome (40x43 pixels) - debout
#define DINO_WIDTH 40
#define DINO_HEIGHT 43

static const uint8_t dino_sprite[] = {
    // Row 0-5: Tête (partie haute)
    0x00, 0x00, 0x0F, 0xFF, 0x00,  // ........################........
    0x00, 0x00, 0x1F, 0xFF, 0x80,  
    0x00, 0x00, 0x17, 0xFF, 0x80,  // oeil (trou)
    0x00, 0x00, 0x1F, 0xFF, 0x80,  
    0x00, 0x00, 0x1F, 0xFF, 0x80,  
    0x00, 0x00, 0x1F, 0xFF, 0x80,  
    // Row 6-9: Tête (partie basse avec bouche)
    0x00, 0x00, 0x1F, 0xFF, 0x80,  
    0x00, 0x00, 0x1F, 0xFC, 0x00,  // bouche ouverte
    0x00, 0x00, 0x1F, 0xFF, 0x80,  
    0x00, 0x00, 0x1F, 0xFF, 0x80,  
    // Row 10-14: Cou et haut du corps
    0x00, 0x00, 0x1F, 0xF0, 0x00,  
    0x00, 0x00, 0x3F, 0xE0, 0x00,  
    0x00, 0x08, 0x7F, 0xE0, 0x00,  // petite bosse (bras)
    0x00, 0x0C, 0xFF, 0xE0, 0x00,  
    0x00, 0x0F, 0xFF, 0xE0, 0x00,  
    // Row 15-19: Corps avec bras
    0x00, 0x1F, 0xFF, 0xF0, 0x00,  
    0x00, 0x3F, 0xFF, 0xF8, 0x00,  
    0x00, 0x7F, 0xFF, 0xFC, 0x00,  
    0x00, 0xFF, 0xFF, 0xFC, 0x00,  
    0x01, 0xFF, 0xFF, 0xF8, 0x00,  
    // Row 20-24: Corps principal
    0x03, 0xFF, 0xFF, 0xF0, 0x00,  
    0x07, 0xFF, 0xFF, 0xE0, 0x00,  
    0x0F, 0xFF, 0xFF, 0xC0, 0x00,  
    0x1F, 0xFF, 0xFF, 0xC0, 0x00,  
    0x3F, 0xFF, 0xFF, 0x80, 0x00,  
    // Row 25-29: Bas du corps et queue
    0x7F, 0xFF, 0xFF, 0x00, 0x00,  
    0xFF, 0xFF, 0xFE, 0x00, 0x00,  
    0xFF, 0xFF, 0xFE, 0x00, 0x00,  
    0xFF, 0xFF, 0xFC, 0x00, 0x00,  
    0x7F, 0xFF, 0xFC, 0x00, 0x00,  
    // Row 30-34: Queue et jambes (haut)
    0x3F, 0xFF, 0xFC, 0x00, 0x00,  
    0x1F, 0xFF, 0xFC, 0x00, 0x00,  
    0x07, 0xFF, 0xFC, 0x00, 0x00,  
    0x01, 0xFF, 0xFC, 0x00, 0x00,  
    0x00, 0x7F, 0xFC, 0x00, 0x00,  
    // Row 35-38: Jambes
    0x00, 0x1F, 0xFE, 0x00, 0x00,  
    0x00, 0x0F, 0x9F, 0x00, 0x00,  
    0x00, 0x0F, 0x0F, 0x00, 0x00,  
    0x00, 0x0F, 0x0F, 0x00, 0x00,  
    // Row 39-42: Pieds
    0x00, 0x0E, 0x0E, 0x00, 0x00,  
    0x00, 0x1E, 0x1E, 0x00, 0x00,  
    0x00, 0x1F, 0x1F, 0x00, 0x00,  
    0x00, 0x0E, 0x0E, 0x00, 0x00,  
};

// Sprite dinosaure jambe gauche levée
static const uint8_t dino_sprite_run1[] = {
    0x00, 0x00, 0x0F, 0xFF, 0x00,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x17, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFC, 0x00,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xF0, 0x00,
    0x00, 0x00, 0x3F, 0xE0, 0x00,
    0x00, 0x08, 0x7F, 0xE0, 0x00,
    0x00, 0x0C, 0xFF, 0xE0, 0x00,
    0x00, 0x0F, 0xFF, 0xE0, 0x00,
    0x00, 0x1F, 0xFF, 0xF0, 0x00,
    0x00, 0x3F, 0xFF, 0xF8, 0x00,
    0x00, 0x7F, 0xFF, 0xFC, 0x00,
    0x00, 0xFF, 0xFF, 0xFC, 0x00,
    0x01, 0xFF, 0xFF, 0xF8, 0x00,
    0x03, 0xFF, 0xFF, 0xF0, 0x00,
    0x07, 0xFF, 0xFF, 0xE0, 0x00,
    0x0F, 0xFF, 0xFF, 0xC0, 0x00,
    0x1F, 0xFF, 0xFF, 0xC0, 0x00,
    0x3F, 0xFF, 0xFF, 0x80, 0x00,
    0x7F, 0xFF, 0xFF, 0x00, 0x00,
    0xFF, 0xFF, 0xFE, 0x00, 0x00,
    0xFF, 0xFF, 0xFE, 0x00, 0x00,
    0xFF, 0xFF, 0xFC, 0x00, 0x00,
    0x7F, 0xFF, 0xFC, 0x00, 0x00,
    0x3F, 0xFF, 0xFC, 0x00, 0x00,
    0x1F, 0xFF, 0xFC, 0x00, 0x00,
    0x07, 0xFF, 0xFC, 0x00, 0x00,
    0x01, 0xFF, 0xFC, 0x00, 0x00,
    0x00, 0x7F, 0xFC, 0x00, 0x00,
    0x00, 0x1F, 0xFC, 0x00, 0x00,
    0x00, 0x0F, 0x9C, 0x00, 0x00,  // jambe gauche pliée
    0x00, 0x0F, 0x00, 0x00, 0x00,
    0x00, 0x0F, 0x00, 0x00, 0x00,
    0x00, 0x1F, 0x00, 0x00, 0x00,
    0x00, 0x1F, 0x80, 0x00, 0x00,
    0x00, 0x0F, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00,
};

// Sprite dinosaure jambe droite levée
static const uint8_t dino_sprite_run2[] = {
    0x00, 0x00, 0x0F, 0xFF, 0x00,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x17, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFC, 0x00,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xFF, 0x80,
    0x00, 0x00, 0x1F, 0xF0, 0x00,
    0x00, 0x00, 0x3F, 0xE0, 0x00,
    0x00, 0x08, 0x7F, 0xE0, 0x00,
    0x00, 0x0C, 0xFF, 0xE0, 0x00,
    0x00, 0x0F, 0xFF, 0xE0, 0x00,
    0x00, 0x1F, 0xFF, 0xF0, 0x00,
    0x00, 0x3F, 0xFF, 0xF8, 0x00,
    0x00, 0x7F, 0xFF, 0xFC, 0x00,
    0x00, 0xFF, 0xFF, 0xFC, 0x00,
    0x01, 0xFF, 0xFF, 0xF8, 0x00,
    0x03, 0xFF, 0xFF, 0xF0, 0x00,
    0x07, 0xFF, 0xFF, 0xE0, 0x00,
    0x0F, 0xFF, 0xFF, 0xC0, 0x00,
    0x1F, 0xFF, 0xFF, 0xC0, 0x00,
    0x3F, 0xFF, 0xFF, 0x80, 0x00,
    0x7F, 0xFF, 0xFF, 0x00, 0x00,
    0xFF, 0xFF, 0xFE, 0x00, 0x00,
    0xFF, 0xFF, 0xFE, 0x00, 0x00,
    0xFF, 0xFF, 0xFC, 0x00, 0x00,
    0x7F, 0xFF, 0xFC, 0x00, 0x00,
    0x3F, 0xFF, 0xFC, 0x00, 0x00,
    0x1F, 0xFF, 0xFC, 0x00, 0x00,
    0x07, 0xFF, 0xFC, 0x00, 0x00,
    0x01, 0xFF, 0xFC, 0x00, 0x00,
    0x00, 0x7F, 0xFC, 0x00, 0x00,
    0x00, 0x1F, 0xFC, 0x00, 0x00,
    0x00, 0x07, 0x1F, 0x00, 0x00,  // jambe droite pliée
    0x00, 0x00, 0x1F, 0x00, 0x00,
    0x00, 0x00, 0x1F, 0x00, 0x00,
    0x00, 0x00, 0x1F, 0x00, 0x00,
    0x00, 0x00, 0x3F, 0x00, 0x00,
    0x00, 0x00, 0x1E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00,
};

// Cactus petit (17x35 pixels)
static const uint8_t cactus_small[] = {
    0x00, 0x60, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00,
    0x01, 0xF8, 0x00,
    0x03, 0xFC, 0x00,
    0x03, 0xFC, 0x00,
    0x03, 0xFC, 0x00,
};

ViewNoInternet::ViewNoInternet(AppState &state, LGFX &lcd)
    : m_state(state), m_lcd(lcd),
      gameOver(false), gameStarted(false), score(0),
      dinoY(0), dinoVelocity(0), isJumping(false), dinoX(30),
      gravity(1200.0f), jumpForce(-500.0f), groundY(220.0f),
      obstacleSpeed(150.0f), nextObstacleTimer(0), nextObstacleDelay(2.0f),
      groundOffset(0), animTimer(0), animFrame(0),
      gameSpeed(1.0f), speedIncrement(0.001f)
{
    // Initialiser le générateur de nombres aléatoires
    srand(esp_timer_get_time());
    
    // Initialiser les obstacles
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        obstacles[i].active = false;
        obstacles[i].scored = false;
    }
    
    resetGame();
}

void ViewNoInternet::resetGame()
{
    gameOver = false;
    gameStarted = false;
    score = 0;
    dinoY = groundY;
    dinoVelocity = 0;
    isJumping = false;
    groundOffset = 0;
    obstacleSpeed = 150.0f;
    nextObstacleTimer = 0;
    nextObstacleDelay = 2.0f;
    gameSpeed = 1.0f;
    
    // Désactiver tous les obstacles
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        obstacles[i].active = false;
        obstacles[i].scored = false;
    }
}

void ViewNoInternet::updateGame(float dt)
{
    if (gameOver)
    {
        return;
    }
    
    if (!gameStarted)
    {
        return;
    }
    
    // Augmenter progressivement la vitesse
    gameSpeed += speedIncrement * dt;
    obstacleSpeed = 150.0f * gameSpeed;
    
    // Animation du dinosaure
    animTimer += dt;
    if (animTimer > 0.1f)
    {
        animTimer = 0;
        animFrame = (animFrame + 1) % 2;
    }
    
    // Physique du saut
    if (isJumping || dinoY < groundY)
    {
        dinoVelocity += gravity * dt;
        dinoY += dinoVelocity * dt;
        
        // Vérifier si le dino atterrit
        if (dinoY >= groundY)
        {
            dinoY = groundY;
            dinoVelocity = 0;
            isJumping = false;
        }
    }
    
    // Défilement du sol
    groundOffset -= obstacleSpeed * dt;
    if (groundOffset < -20)
    {
        groundOffset += 20;
    }
    
    // Mise à jour des obstacles
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        if (obstacles[i].active)
        {
            obstacles[i].x -= obstacleSpeed * dt;
            
            // Incrémenter le score lorsque l'obstacle passe derrière le dinosaure
            if (!obstacles[i].scored && obstacles[i].x + 50 < dinoX)
            {
                obstacles[i].scored = true;
                score++;
            }
            
            // Désactiver si hors écran
            if (obstacles[i].x < -50)
            {
                obstacles[i].active = false;
            }
        }
    }
    
    // Générer de nouveaux obstacles
    nextObstacleTimer += dt;
    if (nextObstacleTimer >= nextObstacleDelay)
    {
        spawnObstacle();
        nextObstacleTimer = 0;
        // Varier le délai entre obstacles
        nextObstacleDelay = 1.5f + (rand() % 100) / 100.0f;
    }
    
    // Vérifier les collisions
    checkCollision();
}

void ViewNoInternet::spawnObstacle()
{
    // Trouver un slot libre
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        if (!obstacles[i].active)
        {
            obstacles[i].active = true;
            obstacles[i].scored = false;
            obstacles[i].x = m_state.screenW + 10;
            
            // Type aléatoire
            int randType = rand() % 100;
            if (randType < 60)
            {
                // Cactus petit
                obstacles[i].type = 0;
                obstacles[i].y = groundY - 35;
            }
            else if (randType < 85)
            {
                // Cactus moyen
                obstacles[i].type = 1;
                obstacles[i].y = groundY - 45;
            }
            else if (randType < 95)
            {
                // Cactus grand
                obstacles[i].type = 2;
                obstacles[i].y = groundY - 55;
            }
            else
            {
                // Oiseau (volant)
                obstacles[i].type = 3;
                obstacles[i].y = groundY - 80 - (rand() % 30);
            }
            
            break;
        }
    }
}

void ViewNoInternet::checkCollision()
{
    // Hitbox du dinosaure (simplifiée)
    int dinoLeft = dinoX + 5;
    int dinoRight = dinoX + 35;
    int dinoTop = dinoY - 40;
    int dinoBottom = dinoY;
    
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        if (!obstacles[i].active)
            continue;

        int obsLeft = 0, obsRight = 0, obsTop = 0, obsBottom = 0;

        switch (obstacles[i].type)
        {
        case 0: // Cactus petit
            obsLeft = obstacles[i].x;
            obsRight = obstacles[i].x + 17;
            obsTop = obstacles[i].y;
            obsBottom = obstacles[i].y + 35;
            break;
        case 1: // Cactus moyen
            obsLeft = obstacles[i].x;
            obsRight = obstacles[i].x + 25;
            obsTop = obstacles[i].y;
            obsBottom = obstacles[i].y + 45;
            break;
        case 2: // Cactus grand
            obsLeft = obstacles[i].x;
            obsRight = obstacles[i].x + 25;
            obsTop = obstacles[i].y;
            obsBottom = obstacles[i].y + 55;
            break;
        case 3: // Oiseau
            obsLeft = obstacles[i].x;
            obsRight = obstacles[i].x + 30;
            obsTop = obstacles[i].y;
            obsBottom = obstacles[i].y + 20;
            break;
        }
        
        // Vérifier collision AABB
        if (dinoRight > obsLeft && dinoLeft < obsRight &&
            dinoBottom > obsTop && dinoTop < obsBottom)
        {
            gameOver = true;
            return;
        }
    }
}

void ViewNoInternet::renderDino(LGFX_Sprite &spr)
{
    uint16_t dinoColor = m_lcd.color565(83, 83, 83);
    
    int y = (int)dinoY;
    int x = dinoX;
    
    // Sélectionner le sprite approprié
    const uint8_t* sprite;
    if (isJumping || dinoY < groundY - 1)
    {
        // Sprite statique pendant le saut
        sprite = dino_sprite;
    }
    else if (animFrame == 0)
    {
        sprite = dino_sprite_run1;
    }
    else
    {
        sprite = dino_sprite_run2;
    }
    
    // Dessiner le sprite bitmap
    int spriteY = y - DINO_HEIGHT;
    
    for (int row = 0; row < DINO_HEIGHT; row++)
    {
        for (int col = 0; col < DINO_WIDTH; col++)
        {
            int byteIndex = row * 5 + col / 8;
            int bitIndex = 7 - (col % 8);
            
            if (sprite[byteIndex] & (1 << bitIndex))
            {
                spr.drawPixel(x + col, spriteY + row, dinoColor);
            }
        }
    }
}

void ViewNoInternet::renderObstacles(LGFX_Sprite &spr)
{
    uint16_t obstacleColor = m_lcd.color565(83, 83, 83);
    
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        if (!obstacles[i].active)
            continue;
        
        int x = obstacles[i].x;
        int y = obstacles[i].y;
        
        switch (obstacles[i].type)
        {
        case 0: // Cactus petit
            spr.fillRect(x + 6, y, 5, 35, obstacleColor);
            spr.fillRect(x, y + 10, 5, 8, obstacleColor);
            spr.fillRect(x + 12, y + 15, 5, 8, obstacleColor);
            break;
            
        case 1: // Cactus moyen
            spr.fillRect(x + 8, y, 6, 45, obstacleColor);
            spr.fillRect(x, y + 12, 6, 10, obstacleColor);
            spr.fillRect(x + 14, y + 18, 6, 10, obstacleColor);
            spr.fillRect(x + 3, y + 8, 3, 3, obstacleColor);
            break;
            
        case 2: // Cactus grand
            spr.fillRect(x + 10, y, 8, 55, obstacleColor);
            spr.fillRect(x, y + 15, 8, 12, obstacleColor);
            spr.fillRect(x + 18, y + 20, 8, 12, obstacleColor);
            spr.fillRect(x + 3, y + 10, 4, 4, obstacleColor);
            spr.fillRect(x + 20, y + 15, 4, 4, obstacleColor);
            break;
            
        case 3: // Oiseau (ptérodactyle simplifié)
            // Corps
            spr.fillRect(x + 10, y + 8, 12, 8, obstacleColor);
            // Tête
            spr.fillRect(x + 22, y + 6, 8, 6, obstacleColor);
            // Ailes
            if (animFrame == 0)
            {
                spr.fillRect(x, y, 10, 4, obstacleColor);
                spr.fillRect(x + 22, y, 8, 4, obstacleColor);
            }
            else
            {
                spr.fillRect(x, y + 8, 10, 4, obstacleColor);
                spr.fillRect(x + 22, y + 8, 8, 4, obstacleColor);
            }
            break;
        }
    }
}

void ViewNoInternet::renderGround(LGFX_Sprite &spr)
{
    uint16_t groundColor = m_lcd.color565(83, 83, 83);
    
    // Ligne du sol
    int groundLine = (int)groundY;
    spr.drawLine(0, groundLine, m_state.screenW, groundLine, groundColor);
    
    // Motif du sol (petits traits pour simuler le défilement)
    int offset = (int)groundOffset;
    for (int x = offset; x < m_state.screenW; x += 20)
    {
        spr.fillRect(x, groundLine + 2, 10, 2, groundColor);
    }
}

void ViewNoInternet::renderScore(LGFX_Sprite &spr)
{
    // Afficher le score en haut à droite
    spr.setTextDatum(TR_DATUM);
    spr.setTextColor(m_lcd.color565(83, 83, 83));
    spr.setTextSize(1);
    
    char scoreText[20];
    sprintf(scoreText, "%05d", score);
    spr.drawString(scoreText, m_state.screenW - 10, 10);
    
    // Message Game Over si nécessaire
    if (gameOver)
    {
        spr.setTextDatum(MC_DATUM);
        spr.setTextSize(2);
        spr.setTextColor(m_lcd.color565(83, 83, 83));
        spr.drawString("GAME OVER", m_state.screenW / 2, 80);
        spr.setTextSize(1);
        spr.drawString("Tap to restart", m_state.screenW / 2, 110);
    }
    else if (!gameStarted)
    {
        spr.setTextDatum(MC_DATUM);
        spr.setTextSize(1);
        spr.setTextColor(m_lcd.color565(83, 83, 83));
        spr.drawString("Tap to start", m_state.screenW / 2, 80);
    }
}

void ViewNoInternet::renderGame(LGFX_Sprite &spr)
{
    // Fond blanc
    spr.fillScreen(m_lcd.color565(255, 255, 255));
    
    // Rendu des éléments du jeu
    renderGround(spr);
    renderObstacles(spr);
    renderDino(spr);
    renderScore(spr);
}

void ViewNoInternet::render(LGFX &display, LGFX_Sprite &spr)
{
    // Utiliser le delta time calculé globalement
    float dt = m_state.dt;
    
    // Mise à jour de la logique du jeu
    updateGame(dt);
    
    // Rendu du jeu
    renderGame(spr);
}

bool ViewNoInternet::handleTouch(int x, int y)
{
    if (y < 240) {
        return false;
    }

    if (gameOver)
    {
        // Redémarrer le jeu
        resetGame();
        return true;
    }
    
    if (!gameStarted)
    {
        // Démarrer le jeu
        gameStarted = true;
        return true;
    }
    
    // Faire sauter le dinosaure
    if (!isJumping && dinoY >= groundY - 1)
    {
        isJumping = true;
        dinoVelocity = jumpForce;
        return true;
    }
    
    return true;
}
