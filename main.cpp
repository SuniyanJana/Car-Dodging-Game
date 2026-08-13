#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <cmath>

using namespace sf;
using namespace std;

// ============================================================
// ENEMY CLASS
// ============================================================

struct Enemy
{
    Sprite sprite;
    float speed;
    int lane;

    Enemy(Texture& texture, float x, float y, float scale,
          float enemySpeed, int enemyLane)
    {
        sprite.setTexture(texture);
        sprite.setScale(scale, scale);
        sprite.setPosition(x, y);

        speed = enemySpeed;
        lane = enemyLane;
    }

    void update(float dt)
    {
        sprite.move(0.0f, speed * dt * 60.0f);
    }
};

// ============================================================
// MAIN
// ============================================================

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    // ========================================================
    // WINDOW
    // ========================================================

    const float WINDOW_WIDTH = 900.0f;
    const float WINDOW_HEIGHT = 700.0f;

    RenderWindow window(
        VideoMode(static_cast<unsigned int>(WINDOW_WIDTH),
                  static_cast<unsigned int>(WINDOW_HEIGHT)),
        "Car Dodging Game"
    );

    window.setFramerateLimit(60);

    // ========================================================
    // LOAD TEXTURES
    // ========================================================

    Texture playerTexture;
    Texture redTexture1;
    Texture redTexture2;
    Texture yellowTexture1;
    Texture yellowTexture2;
    Texture yellowTexture3;

    if (!playerTexture.loadFromFile("Assets/WhiteCar.png"))
    {
        cout << "Error: Could not load Assets/WhiteCar.png\n";
        return 1;
    }

    if (!redTexture1.loadFromFile("Assets/RedCar1.png"))
    {
        cout << "Error: Could not load Assets/RedCar1.png\n";
        return 1;
    }

    if (!redTexture2.loadFromFile("Assets/RedCar2.png"))
    {
        cout << "Error: Could not load Assets/RedCar2.png\n";
        return 1;
    }

    if (!yellowTexture1.loadFromFile("Assets/YellowCar1.png"))
    {
        cout << "Error: Could not load Assets/YellowCar1.png\n";
        return 1;
    }

    if (!yellowTexture2.loadFromFile("Assets/YellowCar2.png"))
    {
        cout << "Error: Could not load Assets/YellowCar2.png\n";
        return 1;
    }

    if (!yellowTexture3.loadFromFile("Assets/YellowCar3.png"))
    {
        cout << "Error: Could not load Assets/YellowCar3.png\n";
        return 1;
    }

    vector<Texture*> enemyTextures =
    {
        &redTexture1,
        &redTexture2,
        &yellowTexture1,
        &yellowTexture2,
        &yellowTexture3
    };

    // ========================================================
    // ROAD SETTINGS
    // ========================================================

    const int LANES = 4;

    const float ROAD_WIDTH = 400.0f;

    const float ROAD_LEFT =
        WINDOW_WIDTH / 2.0f - ROAD_WIDTH / 2.0f;

    const float LANE_WIDTH =
        ROAD_WIDTH / static_cast<float>(LANES);

    float lanePosition[LANES];

    for (int i = 0; i < LANES; i++)
    {
        lanePosition[i] =
            ROAD_LEFT +
            i * LANE_WIDTH +
            LANE_WIDTH / 2.0f;
    }

    // ========================================================
    // CAR SCALE
    // ========================================================

    const float CAR_SCALE = 0.45f;

    // ========================================================
    // PLAYER
    // ========================================================

    Sprite player;

    player.setTexture(playerTexture);
    player.setScale(CAR_SCALE, CAR_SCALE);

    float playerWidth =
        playerTexture.getSize().x * CAR_SCALE;

    float playerHeight =
        playerTexture.getSize().y * CAR_SCALE;

    int playerLane = 1;

    player.setPosition(
        lanePosition[playerLane] - playerWidth / 2.0f,
        WINDOW_HEIGHT - playerHeight - 30.0f
    );

    // ========================================================
    // FONT
    // ========================================================

    Font font;

    if (!font.loadFromFile("Assets/DejaVuSans-Bold.ttf"))
    {
        cout << "Error: Could not load font.\n";
        return 1;
    }

    // ========================================================
    // TEXT
    // ========================================================

    Text menuText;
    Text scoreText;
    Text speedText;
    Text infoText;

    menuText.setFont(font);
    scoreText.setFont(font);
    speedText.setFont(font);
    infoText.setFont(font);

    menuText.setCharacterSize(30);
    menuText.setFillColor(Color::White);

    menuText.setString(
        "CAR DODGING GAME\n\n"
        "E - EASY\n"
        "M - MEDIUM\n"
        "H - HARD\n\n"
        "Use LEFT / RIGHT to move"
    );

    FloatRect menuBounds = menuText.getLocalBounds();

    menuText.setPosition(
        WINDOW_WIDTH / 2.0f -
            menuBounds.width / 2.0f,
        WINDOW_HEIGHT / 2.0f -
            menuBounds.height / 2.0f
    );

    scoreText.setCharacterSize(22);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(20.0f, 15.0f);

    speedText.setCharacterSize(22);
    speedText.setFillColor(Color::White);

    FloatRect speedBounds = speedText.getLocalBounds();

    speedText.setPosition(
        WINDOW_WIDTH - 170.0f,
        15.0f
    );

    infoText.setCharacterSize(28);
    infoText.setFillColor(Color::White);

    // ========================================================
    // GAME VARIABLES
    // ========================================================

    vector<Enemy> enemies;

    Clock deltaClock;
    Clock spawnClock;
    Clock scoreClock;

    bool gameStarted = false;
    bool gameOver = false;
    bool paused = false;

    float spawnDelay = 1.5f;

    float gameSpeed = 2.0f;

    float selectedSpeed = 2.0f;

    float score = 0.0f;

    float roadOffset = 0.0f;

    // ========================================================
    // GAME LOOP
    // ========================================================

    while (window.isOpen())
    {
        // ====================================================
        // DELTA TIME
        // ====================================================

        float dt =
            deltaClock.restart().asSeconds();

        // Prevent huge movement if window freezes
        if (dt > 0.1f)
            dt = 0.1f;

        // ====================================================
        // EVENTS
        // ====================================================

        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }

            if (event.type == Event::KeyPressed)
            {
                // =================================================
                // MENU
                // =================================================

                if (!gameStarted)
                {
                    // EASY
                    if (event.key.code == Keyboard::E)
                    {
                        spawnDelay = 1.5f;
                        gameSpeed = 2.0f;
                        selectedSpeed = 2.0f;

                        gameStarted = true;

                        spawnClock.restart();
                        scoreClock.restart();
                    }

                    // MEDIUM
                    else if (event.key.code == Keyboard::M)
                    {
                        spawnDelay = 1.1f;
                        gameSpeed = 4.0f;
                        selectedSpeed = 4.0f;

                        gameStarted = true;

                        spawnClock.restart();
                        scoreClock.restart();
                    }

                    // HARD
                    else if (event.key.code == Keyboard::H)
                    {
                        spawnDelay = 0.7f;
                        gameSpeed = 6.0f;
                        selectedSpeed = 6.0f;

                        gameStarted = true;

                        spawnClock.restart();
                        scoreClock.restart();
                    }
                }

                // =================================================
                // GAME CONTROLS
                // =================================================

                else
                {
                    // ---------------------------------------------
                    // PAUSE
                    // ---------------------------------------------

                    if (event.key.code == Keyboard::P)
                    {
                        if (!gameOver)
                        {
                            paused = !paused;

                            // Prevent time jump after unpausing
                            deltaClock.restart();

                            if (!paused)
                            {
                                spawnClock.restart();
                                scoreClock.restart();
                            }
                        }
                    }

                    // ---------------------------------------------
                    // RESTART
                    // ---------------------------------------------

                    if (event.key.code == Keyboard::R &&
                        gameOver)
                    {
                        enemies.clear();

                        gameOver = false;
                        paused = false;

                        score = 0.0f;

                        gameSpeed = selectedSpeed;

                        playerLane = 1;

                        player.setPosition(
                            lanePosition[playerLane] -
                                playerWidth / 2.0f,
                            WINDOW_HEIGHT -
                                playerHeight -
                                30.0f
                        );

                        roadOffset = 0.0f;

                        spawnClock.restart();
                        scoreClock.restart();
                        deltaClock.restart();
                    }

                    // ---------------------------------------------
                    // PLAYER MOVEMENT
                    // ---------------------------------------------

                    if (!gameOver && !paused)
                    {
                        // LEFT
                        if (event.key.code == Keyboard::Left)
                        {
                            if (playerLane > 0)
                            {
                                playerLane--;

                                player.setPosition(
                                    lanePosition[playerLane] -
                                        playerWidth / 2.0f,
                                    player.getPosition().y
                                );
                            }
                        }

                        // RIGHT
                        if (event.key.code == Keyboard::Right)
                        {
                            if (playerLane < LANES - 1)
                            {
                                playerLane++;

                                player.setPosition(
                                    lanePosition[playerLane] -
                                        playerWidth / 2.0f,
                                    player.getPosition().y
                                );
                            }
                        }
                    }
                }
            }
        }

        // ========================================================
        // UPDATE GAME
        // ========================================================

        if (gameStarted &&
            !paused &&
            !gameOver)
        {
            // ====================================================
            // SCORE
            // ====================================================

            if (scoreClock.getElapsedTime().asSeconds() >= 1.0f)
            {
                score += 1.0f;

                scoreClock.restart();
            }

            // ====================================================
            // SPAWN ENEMY
            // ====================================================

            if (spawnClock.getElapsedTime().asSeconds() >=
                spawnDelay)
            {
                spawnClock.restart();

                int lane =
                    rand() % LANES;

                float spawnY = -180.0f;

                bool safe = true;

                // Check whether another car is already
                // near the top of this lane
                for (const auto& enemy : enemies)
                {
                    if (enemy.lane == lane)
                    {
                        float distance =
                            abs(
                                enemy.sprite.getPosition().y -
                                spawnY
                            );

                        if (distance < 180.0f)
                        {
                            safe = false;
                            break;
                        }
                    }
                }

                if (safe)
                {
                    Texture* texture =
                        enemyTextures[
                            rand() %
                            enemyTextures.size()
                        ];

                    float enemyWidth =
                        texture->getSize().x *
                        CAR_SCALE;

                    enemies.emplace_back(
                        *texture,
                        lanePosition[lane] -
                            enemyWidth / 2.0f,
                        spawnY,
                        CAR_SCALE,
                        4.0f + gameSpeed,
                        lane
                    );
                }
            }

            // ====================================================
            // MOVE ENEMIES
            // ====================================================

            for (auto& enemy : enemies)
            {
                enemy.update(dt);
            }

            // ====================================================
            // COLLISION DETECTION
            // ====================================================

            FloatRect playerBounds =
                player.getGlobalBounds();

            // Reduce collision area slightly
            playerBounds.left += 8.0f;
            playerBounds.width -= 16.0f;

            playerBounds.top += 10.0f;
            playerBounds.height -= 20.0f;

            for (auto& enemy : enemies)
            {
                FloatRect enemyBounds =
                    enemy.sprite.getGlobalBounds();

                enemyBounds.left += 8.0f;
                enemyBounds.width -= 16.0f;

                enemyBounds.top += 10.0f;
                enemyBounds.height -= 20.0f;

                if (playerBounds.intersects(enemyBounds))
                {
                    gameOver = true;

                    // Put enemy slightly above player
                    float enemyHeight =
                        enemy.sprite
                            .getGlobalBounds()
                            .height;

                    enemy.sprite.setPosition(
                        enemy.sprite.getPosition().x,
                        player.getPosition().y -
                            enemyHeight +
                            5.0f
                    );

                    break;
                }
            }

            // ====================================================
            // REMOVE CARS THAT LEFT SCREEN
            // ====================================================

            enemies.erase(
                remove_if(
                    enemies.begin(),
                    enemies.end(),
                    [&](const Enemy& enemy)
                    {
                        return enemy.sprite
                                   .getPosition()
                                   .y > WINDOW_HEIGHT + 50.0f;
                    }
                ),
                enemies.end()
            );

            // ====================================================
            // INCREASE DIFFICULTY
            // ====================================================

            if (gameSpeed < 15.0f)
            {
                gameSpeed +=
                    dt * 0.5f;
            }
        }

        // ========================================================
        // ROAD ANIMATION
        // ========================================================

        if (gameStarted &&
            !paused &&
            !gameOver)
        {
            roadOffset +=
                (250.0f + gameSpeed * 15.0f) *
                dt;

            if (roadOffset >= 100.0f)
            {
                roadOffset -= 100.0f;
            }
        }

        // ========================================================
        // UPDATE TEXT
        // ========================================================

        scoreText.setString(
            "Score: " +
            to_string(static_cast<int>(score))
        );

        stringstream speedStream;

        speedStream << "Speed: "
                    << fixed
                    << setprecision(1)
                    << gameSpeed;

        speedText.setString(
            speedStream.str()
        );

        FloatRect newSpeedBounds =
            speedText.getLocalBounds();

        speedText.setPosition(
            WINDOW_WIDTH -
                newSpeedBounds.width -
                20.0f,
            15.0f
        );

        // ========================================================
        // GAME STATUS TEXT
        // ========================================================

        if (gameOver)
        {
            infoText.setString(
                "GAME OVER\n"
                "Press R to Restart"
            );
        }
        else if (paused)
        {
            infoText.setString(
                "PAUSED\n"
                "Press P to Continue"
            );
        }
        else
        {
            infoText.setString("");
        }

        FloatRect infoBounds =
            infoText.getLocalBounds();

        infoText.setPosition(
            WINDOW_WIDTH / 2.0f -
                infoBounds.width / 2.0f,
            50.0f
        );

        // ========================================================
        // DRAW
        // ========================================================

        window.clear(
            Color(25, 25, 25)
        );

        // ========================================================
        // MENU
        // ========================================================

        if (!gameStarted)
        {
            window.draw(menuText);
        }

        // ========================================================
        // GAME
        // ========================================================

        else
        {
            // ----------------------------------------------------
            // GRASS / BACKGROUND
            // ----------------------------------------------------

            RectangleShape background(
                Vector2f(
                    WINDOW_WIDTH,
                    WINDOW_HEIGHT
                )
            );

            background.setFillColor(
                Color(35, 120, 45)
            );

            background.setPosition(
                0.0f,
                0.0f
            );

            window.draw(background);

            // ----------------------------------------------------
            // ROAD
            // ----------------------------------------------------

            RectangleShape road(
                Vector2f(
                    ROAD_WIDTH,
                    WINDOW_HEIGHT
                )
            );

            road.setPosition(
                ROAD_LEFT,
                0.0f
            );

            road.setFillColor(
                Color(60, 60, 60)
            );

            window.draw(road);

            // ----------------------------------------------------
            // ROAD EDGES
            // ----------------------------------------------------

            RectangleShape leftEdge(
                Vector2f(6.0f, WINDOW_HEIGHT)
            );

            leftEdge.setPosition(
                ROAD_LEFT,
                0.0f
            );

            leftEdge.setFillColor(
                Color::White
            );

            window.draw(leftEdge);

            RectangleShape rightEdge(
                Vector2f(6.0f, WINDOW_HEIGHT)
            );

            rightEdge.setPosition(
                ROAD_LEFT +
                ROAD_WIDTH -
                6.0f,
                0.0f
            );

            rightEdge.setFillColor(
                Color::White
            );

            window.draw(rightEdge);

            // ----------------------------------------------------
            // LANE LINES
            // ----------------------------------------------------

            for (int lane = 1;
                 lane < LANES;
                 lane++)
            {
                float lineX =
                    ROAD_LEFT +
                    lane * LANE_WIDTH;

                for (float y = -100.0f;
                     y < WINDOW_HEIGHT + 100.0f;
                     y += 100.0f)
                {
                    RectangleShape line(
                        Vector2f(
                            6.0f,
                            50.0f
                        )
                    );

                    line.setPosition(
                        lineX - 3.0f,
                        y + roadOffset
                    );

                    line.setFillColor(
                        Color::White
                    );

                    window.draw(line);
                }
            }

            // ----------------------------------------------------
            // PLAYER
            // ----------------------------------------------------

            window.draw(player);

            // ----------------------------------------------------
            // ENEMY CARS
            // ----------------------------------------------------

            for (const auto& enemy : enemies)
            {
                window.draw(
                    enemy.sprite
                );
            }

            // ----------------------------------------------------
            // UI
            // ----------------------------------------------------

            window.draw(scoreText);
            window.draw(speedText);
            window.draw(infoText);
        }

        // ========================================================
        // DISPLAY
        // ========================================================

        window.display();
    }

    return 0;
}