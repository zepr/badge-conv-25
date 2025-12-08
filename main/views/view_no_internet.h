#ifndef VIEW_NO_INTERNET_H
#define VIEW_NO_INTERNET_H

#include "view.h"
#include "../state.h"
#include "../lgfx_custom.h"

// Structure pour les obstacles (cactus et oiseaux)
struct Obstacle
{
    int x;
    int y;
    int type; // 0 = cactus petit, 1 = cactus moyen, 2 = cactus grand, 3 = oiseau
    bool active;
    bool scored; // Indique si l'obstacle a déjà été compté dans le score
};

class ViewNoInternet : public View
{
public:
    ViewNoInternet(AppState &state, LGFX &lcd);
    void render(LGFX &display, LGFX_Sprite &spr) override;
    bool handleTouch(int x, int y) override;

    void updateGame(float dt);
    void renderGame(LGFX_Sprite &spr);
    void renderDino(LGFX_Sprite &spr);
    void renderObstacles(LGFX_Sprite &spr);
    void renderGround(LGFX_Sprite &spr);
    void renderScore(LGFX_Sprite &spr);
    void checkCollision();
    void spawnObstacle();
    void resetGame();

private:
    AppState &m_state;
    LGFX &m_lcd;
    
    // État du jeu
    bool gameOver;
    bool gameStarted;
    int score;
    
    // Dinosaure
    float dinoY;        // Position Y du dinosaure
    float dinoVelocity; // Vélocité verticale
    bool isJumping;     // Le dino est en l'air
    int dinoX;          // Position X fixe du dino
    
    // Physique
    float gravity;
    float jumpForce;
    float groundY;
    
    // Obstacles
    static const int MAX_OBSTACLES = 3;
    Obstacle obstacles[MAX_OBSTACLES];
    float obstacleSpeed;
    float nextObstacleTimer;
    float nextObstacleDelay;
    
    // Défilement du sol
    float groundOffset;
    
    // Animation
    float animTimer;
    int animFrame;
    
    // Vitesse du jeu
    float gameSpeed;
    float speedIncrement;
};

#endif // VIEW_NO_INTERNET_H
