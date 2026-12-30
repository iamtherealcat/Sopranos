#pragma once
#include "../headers/screen.hpp"
namespace tests {
using namespace studio;
inline bool motion() {
    for (int rate : {30, 60, 144}) {
        Iris a;
        a.start(120, 250);
        a.start(50, 60);
        a.tick(0);
        if (a.radius(W, H) || a.x != 120)
            return false;
        float t = 0;
        for (int i = 0; i < rate; i++) {
            a.tick(1.f / rate);
            t = follow(t, 1, 16, 1.f / rate);
        }
        if (a.active() || !a.light || t != 1)
            return false;
        a.toggle(120, 250);
        a.tick(.24f);
        auto r = a.radius(W, H);
        a.toggle(120, 250);
        if (a.radius(W, H) != r || !a.destination())
            return false;
        a.tick(.25f);
        if (a.active() || !a.light)
            return false;
    }
    return true;
}
inline void mouse(ImGuiIO &io, float x, float y, bool down) {
    io.AddMousePosEvent(x, y);
    io.AddMouseButtonEvent(0, down);
}
inline void idle(ImGuiIO &io) { mouse(io, 1350, 508, false); }
inline void click(ImGuiIO &io, int step, int start, float x, float y) {
    if (step >= start - 5 && step <= start + 5)
        mouse(io, x, y, step >= start && step < start + 4);
}
constexpr int end = 1259;
inline void route(Screen &s, ImGuiIO &io, int i) {
    float a = s.x, b = s.y;
    struct Point {
        int t;
        float x, y;
    };
    static constexpr Point keys[] = {
        {0, 431, 243},    {311, 466, 108},  {321, 466, 108},  {344, 91, 200},   {354, 91, 200},
        {402, 565, 461},  {412, 565, 461},  {422, 350, 160},  {432, 350, 160},  {441, 335, 245},
        {451, 335, 245},  {461, 579, 510},  {471, 579, 510},  {483, 748, 339},  {501, 748, 339},
        {509, 723, 560},  {519, 723, 560},  {531, 1163, 312}, {564, 1295, 312}, {585, 180, 675},
        {595, 180, 675},  {639, 86, 500},   {649, 86, 500},   {680, 879, 295},  {690, 879, 295},
        {725, 573, 124},  {735, 573, 124},  {759, 181, 675},  {769, 181, 675},  {815, 699, 466},
        {825, 699, 466},  {867, 71, 540},   {877, 71, 540},   {912, 297, 186},  {922, 297, 186},
        {949, 87, 352},   {959, 87, 352},   {992, 87, 152},   {1002, 87, 152},  {1040, 90, 200},
        {1050, 90, 200},  {1101, 538, 201}, {1111, 538, 201}, {1125, 518, 255}, {1135, 518, 255},
        {1161, 424, 506}, {1171, 424, 506}, {1197, 493, 546}, {1207, 493, 546}, {1230, 814, 566},
        {1240, 814, 566}};
    auto l = keys[0];
    for (auto k : keys) {
        if (k.t > i) {
            float u = smooth(float(i - l.t) / (k.t - l.t));
            float curve = 4 * u * (1 - u) * ((k.t % 13) - 6) * .014f;
            mouse(io, a + l.x + (k.x - l.x) * u - (k.y - l.y) * curve,
                  b + l.y + (k.y - l.y) * u + (k.x - l.x) * curve, false);
            break;
        }
        l = k;
    }
    if (i >= keys[std::size(keys) - 1].t)
        mouse(io, a + l.x, b + l.y, false);
    click(io, i, 316, a + 466, b + 108);
    click(io, i, 349, a + 91, b + 200);
    click(io, i, 407, a + 565, b + 461);
    click(io, i, 427, a + 350, b + 160);
    click(io, i, 446, a + 335, b + 245);
    click(io, i, 466, a + 579, b + 510);
    if (i >= 483 && i <= 501)
        mouse(io, a + 748, b + 339, i < 501);
    click(io, i, 514, a + 723, b + 560);
    if (i >= 531 && i <= 564)
        mouse(io, a + 1163 + (i - 531) * 4, b + 312, i < 564);
    click(io, i, 590, a + 180, b + 675);
    click(io, i, 644, a + 86, b + 500);
    click(io, i, 685, a + 879, b + 295);
    click(io, i, 730, a + 573, b + 124);
    click(io, i, 764, a + 181, b + 675);
    click(io, i, 820, a + 699, b + 466);
    click(io, i, 872, a + 71, b + 540);
    click(io, i, 917, a + 297, b + 186);
    click(io, i, 954, a + 87, b + 352);
    click(io, i, 997, a + 87, b + 152);
    click(io, i, 1045, a + 90, b + 200);
    click(io, i, 1106, a + 538, b + 201);
    click(io, i, 1130, a + 518, b + 255);
    click(io, i, 1166, a + 424, b + 506);
    click(io, i, 1202, a + 493, b + 546);
    click(io, i, 1235, a + 814, b + 566);
}
inline bool snapshot(int i) {
    for (int n : {155, 306, 395, 499, 579, 596, 639, 714, 808, 859, 941, 980, 1032, 1092, 1195})
        if (i == n)
            return true;
    return false;
}
inline bool check(Screen &s, int i) {
    switch (i) {
    case 306:
        return s.tab == 0;
    case 395:
        return s.tab == 2 && s.open > .97f;
    case 499:
        return s.popup == Popup::colour;
    case 579:
        return s.model.yaw > 1;
    case 639:
        return s.light && !s.iris.active();
    case 714:
        return s.tab == 12 && s.scene == 1;
    case 859:
        return s.scene == 2 && !s.light && s.water > .9f;
    case 941:
        return s.tab == 10 && s.loaded == 1;
    case 980:
        return s.tab == 5;
    case 1032:
        return s.tab == 1;
    case 1092:
        return s.tab == 2;
    case 1195:
        return s.expanded && s.details == 3;
    case 1250:
        return s.popup == Popup::none;
    }
    return true;
}
inline void match(Screen &s, float t, ImGuiIO &io) {
    idle(io);
    s.time = t;
    int page = t < 18.7f    ? 0
               : t < 19.35f ? 1
               : t < 62.6f  ? 2
               : t < 63.2f  ? 3
               : t < 63.7f  ? 4
               : t < 64.45f ? 5
               : t < 64.8f  ? 6
               : t < 65.6f  ? 7
               : t < 66.6f  ? 10
               : t < 77.2f  ? 12
               : t < 80.7f  ? 2
               : t < 88.4f  ? 12
               : t < 93.3f  ? 0
               : t < 94.5f  ? 5
               : t < 95.4f  ? 10
               : t < 97.3f  ? 12
               : t < 100.6f ? 10
               : t < 114.5f ? 12
               : t < 125.6f ? 2
               : t < 128.7f ? 12
               : t < 150    ? 2
               : t < 155    ? 12
               : t < 170.4f ? 2
               : t < 174.8f ? 12
               : t < 177    ? 10
               : t < 177.9  ? 7
               : t < 179    ? 8
               : t < 181    ? 4
                            : 2;
    if (page != s.tab)
        s.select(page);
    if (t > 7)
        s.value[1].v = 163;
    if (t > 10)
        s.value[3].v = 87;
    if (t > 14) {
        s.value[4].on = true;
        s.value[6].on = s.value[7].on = false;
    }
    if (t > 16)
        s.value[5].item = 1;
    if (t > 33)
        s.value[30].item = 1;
    if (t > 41)
        s.value[33].on = true;
    if (t > 44) {
        s.model.side[0] = 1;
        s.model.side[1] = -1;
    }
    if (t > 43)
        s.value[36].on = true;
    if (t > 49)
        s.value[38].c = t < 53 ? rgb(0xdcb908) : rgb(0xdc00ab);
    if (t > 53)
        s.value[39].v = 1400;
    if (t > 83)
        s.value[81].on = true;
    s.choose(t < 70 ? 0 : t < 87 ? 1 : t < 106.5f ? 2 : t < 127 ? 3 : t < 150 ? 1 : t < 152 ? 0 : 2);
    constexpr float waves[][2] = {
        {29.9f, 31.2f},     {58.6f, 74.4f},   {104.33f, 105.73f}, {111.37f, 122.8f},
        {156.2f, 157.2f},   {157.9f, 158.27f}, {158.83f, 159.47f}, {160.33f, 161.23f},
        {162.f, 162.43f},   {163.13f, 163.73f}};
    bool target = false;
    for (auto &wave : waves)
        target |= t >= wave[0] && t < wave[1];
    if (target != s.iris.destination())
        s.iris.toggle(s.x + 181, s.y + 675);
    if (t > 134 && t < 150) {
        s.model.want = 1.34f;
        s.model.target = std::min(6.283f, (t - 134) * .65f);
    }
    if (t > 150)
        s.model.want = 1;
    if (t > 49 && t < 55.8f) {
        if (s.owner < 0)
            s.palette(38, s.x + 580, s.y + 320);
        s.hue = .14f + .728f * smooth((t - 51.8f) / 1.3f);
    } else if (t > 7.5 && t < 9) {
        if (s.owner < 0)
            s.trigger(Popup::bind, 0, s.x + 270, s.y + 60, 280, 72);
    } else if (t > 32.2 && t < 41) {
        if (s.owner < 0)
            s.trigger(Popup::bind, 31, s.x + 270, s.y + 218, 280, 72);
        s.value[31].hold = true;
        s.expanded = t > 33;
        s.details = t < 35 ? 0 : t < 37 ? 1 : t < 39 ? 2 : 3;
        s.boxing = t > 35.6f && t < 36.7f;
    } else
        s.dismiss();
}
} // namespace tests
