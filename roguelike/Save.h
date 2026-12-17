#pragma once
#include "Game.h"
#include <fstream>
#include <iostream>

class BricksMemery {
public:
    struct BrickSnapshot {
        float x, y;
        bool isActive;
        int hitPoints;
        int hitCount;
    };

    std::vector<BrickSnapshot> simple;
    std::vector<BrickSnapshot> durable;
};

class SaveManager {
public:
    static bool SaveToFile(const std::string& filename, const GameState& state) {
        BricksMemery m;
        TakeSnapshot(state, m);
        return WriteFile(filename, m);
    }

    static bool LoadFromFile(const std::string& filename, GameState& state) {
        BricksMemery m;
        if (!ReadFile(filename, m)) return false;
        return ApplySnapshot(state, m);
    }

private:
    // снимок
    static void TakeSnapshot(const GameState& state, BricksMemery& m) {
        for (int i = 0; i < state.cubeCount; ++i) {
            const Brick& b = *state.bricks[i];
            m.simple.push_back({ b.position.x, b.position.y, b.isActive, b.hitPoints, b.hitCount });
        }
        for (int i = 0; i < state.simplecubeCount; ++i) {
            const DurableBrick& db = *state.durablebricks[i];
            m.durable.push_back({ db.position.x, db.position.y, db.isActive, db.hitPoints, db.hitCount });
        }
    }

    // восстановление: расставляем кирпичи по снимку
    static bool ApplySnapshot(GameState& state, const BricksMemery& m) {
        if ((int)m.simple.size() != state.cubeCount ||
            (int)m.durable.size() != state.simplecubeCount) {
            std::cerr << "Ошибка: снимок не совпадает с текущим уровнем!\n";
            return false;
        }
        for (int i = 0; i < state.cubeCount; ++i) {
            Brick& b = *state.bricks[i];
            b.position.x = m.simple[i].x;
            b.position.y = m.simple[i].y;
            b.isActive = m.simple[i].isActive;
            b.hitPoints = m.simple[i].hitPoints;
            b.hitCount = m.simple[i].hitCount;
        }
        for (int i = 0; i < state.simplecubeCount; ++i) {
            DurableBrick& db = *state.durablebricks[i];
            db.position.x = m.durable[i].x;
            db.position.y = m.durable[i].y;
            db.isActive = m.durable[i].isActive;
            db.hitPoints = m.durable[i].hitPoints;
            db.hitCount = m.durable[i].hitCount;
        }
        return true;
    }

    static bool WriteFile(const std::string& filename, const BricksMemery& m) {
        std::ofstream f(filename);
        if (!f) {
            std::cerr << "Не удалось открыть файл для сохранения!\n";
            return false;
        }
        f << m.simple.size() << "\n";
        for (const auto& s : m.simple) {
            f << s.x << ' ' << s.y << ' ' << s.isActive << ' '
                << s.hitPoints << ' ' << s.hitCount << '\n';
        }
        f << m.durable.size() << "\n";
        for (const auto& d : m.durable) {
            f << d.x << ' ' << d.y << ' ' << d.isActive << ' '
                << d.hitPoints << ' ' << d.hitCount << '\n';
        }
        return true;
    }

    static bool ReadFile(const std::string& filename, BricksMemery& m) {
        std::ifstream f(filename);
        if (!f) {
            std::cerr << "Файл сохранения не найден!\n";
            return false;
        }

        size_t sc = 0, dc = 0;

        // Сначала читаем количество обычных кирпичей
        if (!(f >> sc)) return false;

        m.simple.resize(sc);

        // Затем данные обычных кирпичей
        for (auto& s : m.simple) {
            if (!(f >> s.x >> s.y >> s.isActive >> s.hitPoints >> s.hitCount))
                return false;
        }

        // Теперь читаем количество прочных кирпичей
        if (!(f >> dc)) return false;

        m.durable.resize(dc);

        // Затем данные прочных кирпичей
        for (auto& d : m.durable) {
            if (!(f >> d.x >> d.y >> d.isActive >> d.hitPoints >> d.hitCount))
                return false;
        }

        return true;
    }
};

void LoadBricks(GameState& state);
