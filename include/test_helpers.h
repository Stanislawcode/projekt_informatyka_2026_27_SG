#ifndef TEST_HELPERS_H
#define TEST_HELPERS_H
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>

#include "ball.h"
#include "brick.h"
#include "paddle.h"
#include "player.h"
#include "window.h"
#include "world.h"

// A file in the system temp folder that is deleted when the object goes out of scope.
struct TempFile
{
    std::filesystem::path path;

    explicit TempFile(const std::string &name)
        : path(std::filesystem::temp_directory_path() / name)
    {
        std::filesystem::remove(path);
    }
    ~TempFile()
    {
        std::error_code ec;
        std::filesystem::remove(path, ec);
    }
    std::string str() const { return path.string(); }

    void write(const std::string &content) const
    {
        std::ofstream f(path);
        f << content;
    }
    std::string read() const
    {
        std::ifstream f(path);
        std::stringstream ss;
        ss << f.rdbuf();
        return ss.str();
    }
};

// Changes the working directory for the lifetime of the object (for code that saves to a fixed file name).
struct ScopedCwd
{
    std::filesystem::path old;

    explicit ScopedCwd(const std::filesystem::path &dir) : old(std::filesystem::current_path())
    {
        std::filesystem::create_directories(dir);
        std::filesystem::current_path(dir);
    }
    ~ScopedCwd() { std::filesystem::current_path(old); }
};

struct SaveBrick
{
    float x, y;
    int hp, points;
};

// Builds the text of a save file in exactly the format GameState writes and reads.
inline std::string makeSave(sf::Vector2f paddle, sf::Vector2f ballPos, sf::Vector2f ballVel,
                            int lives, int score, const std::vector<SaveBrick> &bricks)
{
    std::ostringstream s;
    s << "PADDLE " << paddle.x << " " << paddle.y << "\n";
    s << "BALL " << ballPos.x << " " << ballPos.y << " " << ballVel.x << " " << ballVel.y << "\n";
    s << "PLAYERHP " << lives << "\n";
    s << "SCORE " << score << "\n";
    s << "BLOCKS_COUNT " << bricks.size() << "\n";
    for (const auto &b : bricks)
        s << b.x << " " << b.y << " " << b.hp << " " << b.points << "\n";
    return s.str();
}

// A fresh world, built the same way Game builds it: 800x600 window, 3 lives, score 0, serving phase.
inline World makeWorld()
{
    return World(Paddle({320.f, 500.f}, {100.f, 20.f}, 10.f),
                 Ball({0.f, 0.f}, {100.f, 100.f}, 10.f),
                 Player(3, 0, 0),
                 Window({800.f, 600.f}));
}

// Loads a save into the world and puts it into the Playing phase (ball velocity must be non-zero).
// A far-away brick is always included so the level is never "cleared" by accident.
inline bool loadPlaying(World &world, const TempFile &file,
                        sf::Vector2f ballPos, sf::Vector2f ballVel,
                        int lives = 3, int score = 0,
                        std::vector<SaveBrick> bricks = {{600.f, 25.f, 1, 10}})
{
    file.write(makeSave({320.f, 500.f}, ballPos, ballVel, lives, score, bricks));
    return world.loadFromFile(file.str());
}

#endif
