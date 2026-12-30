#pragma once
#include "figure.hpp"
namespace studio {
struct Screen : Controls {
    Figure model;
    V previewOrigin{};
    int tab = 0, scene = 0, previous = 0, expand = -1, saved = -1, config = -1, loaded = -1, popSection = 0;
    bool freePreview = false, onlyFriends = false, edit = false, friendSet[5]{};
    float blend = 1, fadeIn = 1, open = 0, side = 0, water = 0, dx = 0, dy = 0, hudX = 30, hudY = 30;
    char buffer[2048] = "-- Local editor\n\n";
    std::array<std::array<Value, 512>, 7> profiles;
    std::array<Value, 512> unloaded{};
    bool published[7]{};
    Screen(Fonts fonts);
    void draw();
    void content();
    void navigation();
    void select(int);
    void panel(float a, float b, float w, float h, const char *name, int id = -1);
    void logo(float u, float v, float size, C color);
    void toggleRow(int id, float a, float b, const char *label, const char *desc = "");
    void bar(int id, float a, float b, const char *label, const char *suffix, float max = 100, float lo = 0);
    void dropdown(int id, float a, float b, const char *title, std::vector<std::string> opts);
    void colour(int id, float a, float b, const char *title, const char *desc);
    void dotsButton(int id, float a, float b);
    void visuals();
    void preview();
    void settings();
    void configs();
    void watermark();
    void choose(int id) {
        if (id != scene) {
            previous = scene;
            scene = id;
            blend = 0;
        }
    }
};
} // namespace studio
