#include "headers/screen.hpp"
namespace studio {
namespace {
constexpr const char *names[] = {"Aimbot", "Weapon",  "Visuals", "Players", "Vehicle",
                                 "World",  "Scripts", "Misc",    "Settings"};
constexpr int symbols[] = {0xf140, 0xf05b, 0xf06e, 0xf500, 0xf1b9, 0xf0c2, 0xf15c, 0xf1b2, 0xf013};
constexpr const char *subnames[] = {"Teletransport", "Vehicle",       "Player",
                                    "Configs",       "Cloud Configs", "Menu Settings"};
constexpr int marks[] = {0xf0e7, 0xf1b9, 0xf007, 0xf0c7, 0xf0c2, 0xf009};
} // namespace
Screen::Screen(Fonts f) : Controls(f) {
    for (int i : {0,  2,  6,  7,  10, 14, 15, 18, 20, 31, 32, 34, 35, 42, 43, 45,
                  46, 51, 52, 53, 60, 61, 65, 68, 70, 72, 76, 80, 82, 85, 90, 93}) {
        value[i].on = true;
        anim[i] = 1;
    }
    value[1].v = 90;
    value[12].v = 500;
    value[17].v = 1;
    value[80].on = true;
    value[81].on = false;
    for (int k : {30, 41}) {
        value[k + 8].c = black;
        value[k + 9].v = 1000;
    }
    value[54].c = black;
    value[63].v = 12;
    value[64].v = 25;
    value[67].v = 100;
    for (auto &v : profiles)
        v = value;
}
void Screen::logo(float u, float v, float size, C c) {
    auto p = [&](float a, float b) { return V(u + (a - 40) * size / 80, v + (b - 40) * size / 80); };
    auto path = [&](float a, float b) { dl->PathLineTo(p(a, b)); };
    auto bez = [&](float a, float b, float d, float e, float f, float g) {
        dl->PathBezierCubicCurveTo(p(a, b), p(d, e), p(f, g), 14);
    };
    path(18, 23);
    bez(30, -3, 31, -1, 42, 6);
    bez(51, 11, 53, 4, 58, 8);
    bez(64, 12, 65, 27, 66, 34);
    dl->PathFillConvex(al(c));
    path(22, 45);
    bez(-8, 37, -1, 24, 17, 28);
    bez(43, 32, 65, 40, 78, 42);
    bez(75, 47, 55, 43, 42, 41);
    bez(29, 38, 28, 40, 22, 45);
    dl->PathFillConcave(al(c));
    path(49, 39);
    bez(30, 36, 17, 48, 37, 53);
    bez(49, 56, 63, 59, 50, 69);
    dl->PathStroke(al(c), 0, 6 * size / 80);
    dl->AddLine(p(55, 67), p(72, 74), al(c), size * .075f);
    dl->AddCircleFilled(p(76, 75), size * .036f, al(c));
}
void Screen::select(int page) {
    if (page != tab) {
        tab = page;
        fadeIn = 0;
        dismiss();
    }
    if (page < 7)
        expand = -1;
    if (page >= 7 && page <= 9)
        expand = 7;
    if (page >= 10)
        expand = 8;
}
void Screen::navigation() {
    logo(x + 112, y + 39, 24, ink());
    line(x + 224, y + 1, x + 224, y + 703, fade(black, .62f));
    line(x + 223, y + 1, x + 223, y + 703, fade(white, .047f));
    int selected = tab < 7 ? tab : tab < 10 ? 7 : 8;
    float yy = y + 80;
    for (int i = 0; i < 9; i++) {
        float t = hover(3300 + i, hot(x + 16, yy, 192, 42));
        float on = hover(3320 + i, i == selected, 17);
        float q = std::max(t, on);
        rect(x + 16, yy, 192, 42, fade(ink(), .016f + t * .05f), 8);
        edge(x + 16, yy, 192, 42, fade(black, .045f + q * .5f), 8);
        icon(x + 37, yy + 21, symbols[i], 10, mix(sub(), ink(), q));
        text(x + 50, yy + 21, names[i], 12, mix(muted(), ink(), q), 0, i == selected ? 1 : 0);
        if (tap(x + 16, yy, 192, 42)) {
            if (i < 7)
                select(i);
            else {
                if (expand == i)
                    expand = -1;
                else {
                    select(i == 7 ? 7 : 12);
                    expand = i;
                }
            }
        }
        if (i >= 7) {
            float f = hover(3360 + i, expand == i, 18);
            arrow(x + 186, yy + 21, 1 - 2 * f, mix(sub(), ink(), q));
            if (f > .001f) {
                clip(x + 14, yy + 43, 194, 97 * f);
                float old = alpha;
                alpha *= f;
                line(x + 37, yy + 50, x + 37, yy + 132, fade(ink(), .08f));
                for (int k = 0; k < 3; k++) {
                    int idx = (i - 7) * 3 + k;
                    float cy = yy + 61 + k * 30;
                    bool focus = tab == idx + 7;
                    float t = hover(3380 + idx, hot(x + 40, cy - 14, 168, 28));
                    if (focus)
                        rect(x + 36, cy - 11, 2, 22, ink());
                    C c = mix(muted(), ink(), focus ? 1 : t);
                    icon(x + 55, cy, marks[idx], 10, c);
                    text(x + 70, cy, subnames[idx], 11.7f, c);
                    if (tap(x + 40, cy - 14, 168, 28))
                        select(idx + 7);
                }
                alpha = old;
                pop();
            }
            yy += 100 * f;
        }
        yy += 50;
    }
    line(x + 1, y + 645, x + 223, y + 645, fade(ink(), .047f));
    profile(x + 16, y + 663, 25);
    text(x + 50, y + 669, "oni", 10.9f, ink());
    text(x + 50, y + 683, "Premium", 10.6f, muted(), 0, 0);
    bool hoverTheme = hot(x + 161, y + 660, 29, 30);
    if (hoverTheme)
        glow(x + 181, y + 675, 6, fade(ink(), .25f));
    icon(x + 181, y + 675, light ? 0xf185 : 0xf186, 11, ink());
    if (iris.active() && press && over(x + 161, y + 660, 29, 30)) {
        press = false;
        iris.toggle(x + 181, y + 675);
    } else if (tap(x + 161, y + 660, 29, 30))
        iris.start(x + 181, y + 675);
    float cx = x + 201, cy = y + 675;
    dot(cx, cy, 5.9f, white);
    if (value[83].item == 1) {
        rect(cx - 5, cy - 1, 10, 3, rgb(0x235ec2));
        rect(cx - 4, cy + 2, 8, 2, rgb(0xc4283e));
    } else {
        for (int i = -2; i < 3; i++) {
            float w = sqrtf(32 - 4 * i * i);
            rect(cx - w, cy + 2 * i, w * 2, 1.14f, rgb(0xc1334a));
        }
        rect(cx - 5, cy - 4, 6, 5, rgb(0x354077), 1);
    }
    if (tap(cx - 9, cy - 12, 20, 24)) {
        trigger(Popup::list, 83, cx - 120, cy - 117, 146, 92);
        opts = {"English", "Russian"};
        multi = false;
    }
}
void Screen::panel(float a, float b, float w, float h, const char *name, int id) {
    V uv0 = {(a - x) / 1024, (b - y) / 704}, uv1 = {(a + w - x) / 1024, (b + h - y) / 704};
    if (value[80].on)
        dl->AddImageRounded(effect.blur, {a, b}, {a + w, b + h}, uv0, uv1, al(white), 8);
    rect(a, b, w, h,
         value[80].on ? (light ? IM_COL32(183, 183, 183, 213) : IM_COL32(9, 9, 10, 190))
                      : fade(back(), .047f),
         8);
    edge(a, b, w, h, fade(black, light ? .15f : .56f), 8);
    if (!name)
        return;
    float y1 = b + (id >= 0 ? 26 : 23);
    text(a + 16, y1, name, 12, ink(), 0, 0);
    line(a + 16, 2 * y1 - b, a + w - 16, 2 * y1 - b, fade(black, light ? .23f : .51f));
    if (id >= 0) {
        dotsButton(id, a + w - 70, y1);
        toggle(id, a + w - 50, y1);
    }
}
void Screen::dotsButton(int id, float a, float b) {
    auto q = hover(3500 + id, hot(a - 13, b - 12, 25, 24));
    if (q > .01f)
        rect(a - 12, b - 10, 24, 20, fade(ink(), q * .09f), 4);
    dots(a, b, mix(muted(), ink(), q));
    if (tap(a - 13, b - 12, 25, 24)) {
        trigger(Popup::bind, id, a - 267, b + 18, 280, 72);
        popSection = 0;
    }
}
void Screen::toggleRow(int id, float a, float b, const char *name, const char *desc) {
    bool active = value[id].on;
    float t = hover(3100 + id, hot(a, b - 14, 276, 28));
    text(a, b, name, 12, mix(active ? ink() : muted(), ink(), t), 0, 0);
    if (*desc)
        text(a, b + 20, desc, 10.4f, muted(), 0, 0);
    dotsButton(id, a + 282, b);
    if (tap(a, b - 13, 263, *desc ? 42 : 26))
        value[id].on = !active;
    toggle(id, a + 302, b);
}
void Screen::bar(int id, float a, float b, const char *label, const char *suffix, float max, float lo) {
    float v = value[id].v;
    std::string s = num(v) + suffix;
    if (v >= 1000)
        s = "1." + num(v).substr(1) + suffix;
    text(a, b, label, 12, ink(), 0, 0);
    text(a + 336, b, s, 12, ink(), 1, 1);
    slider(id, a, b + 19, 336, lo, max);
}
void Screen::dropdown(int id, float a, float b, const char *title, std::vector<std::string> opts) {
    text(a, b, title, 12, ink(), 0, 0);
    combo(id, a, b + 13, 336, std::move(opts));
}
void Screen::colour(int id, float a, float b, const char *title, const char *desc) {
    text(a, b, title, 12, ink(), 0, 0);
    text(a, b + 16, desc, 10.4f, muted(), 0, 0);
    auto c = value[id].c;
    text(a + 302, b, "#" + code(c), 11, muted(), 1, 0);
    glow(a + 324, b, 7, fade(ink(), .24f));
    dot(a + 324, b, 7, c);
    if (tap(a + 215, b - 12, 121, 26))
        palette(id, a + 324, b - 190);
}
void Screen::visuals() {
    float a = x + 256, b = y + 16;
    panel(a - 16, b, 368, 576, "Player ESP");
    if (button(40, a, b + 63, 164, 30, "Enemies", !onlyFriends))
        onlyFriends = false;
    if (button(41, a + 172, b + 63, 164, 30, "Friends", onlyFriends))
        onlyFriends = true;
    int k = onlyFriends ? 41 : 30;
    dropdown(k, a, b + 118, "2D Boxing", {"Corners", "Facets", "Off"});
    const char *labels[] = {"Player Name", "Health", "Armor", "Weapon Name", "Distance", "Skeleton ESP"};
    const char *desc[] = {"Display the player's username", "Show current health points and bar",
                          "Show current armor points",     "Display the equipped weapon",
                          "Show distance in meters",       "Draw player bone structure"};
    for (int i = 0; i < 6; i++)
        toggleRow(k + 1 + i, a, b + 185 + 52 * i, labels[i], desc[i]);
    colour(k + 8, a, b + 494, "Standard Player Color", "Base color for outlines and text");
    bar(k + 9, a, b + 539, "Max Render Distance", "m", 1400, 25);
    panel(a + 368, b, 368, 114, "ESP Preview");
    toggleRow(20, a + 384, b + 73, "Show ESP Preview", "Open the 3D preview in a separate window");
}
void Screen::preview() {
    previewOrigin = {-2000, -2000};
    float vis = chase(open, tab == 2 && value[20].on ? 1.f : 0.f, 14);
    if (vis < .005f)
        return;
    float old = alpha;
    alpha *= vis;
    float a = x + 1040 + dx + 16 * (1 - vis), b = y + 82 + dy;
    if (!freePreview && a + 320 > W - insetX()) {
        if (x - 336 >= insetX())
            a = x - 336;
        else {
            x = std::max(insetX(), W - insetX() - 1360.f);
            a = x + 1040;
        }
    }
    a = std::clamp(a, insetX(), W - 320.f - insetX());
    b = std::clamp(b, insetY(), H - 540.f - insetY());
    region(a, b, 320, 540);
    previewOrigin = {a, b};
    dl->AddImageRounded(effect.film, {a, b}, {a + 320, b + 540}, {.28f, 0}, {.72f, 1}, al(white), 11);
    rect(a, b, 320, 540, light ? IM_COL32(203, 203, 205, 217) : IM_COL32(12, 12, 14, 190), 11);
    edge(a, b, 320, 540, fade(black, .34f), 11);
    text(a + 16, b + 32, "ESP Preview", 12, ink(), 0, 0);
    line(a + 16, b + 56, a + 304, b + 56, fade(ink(), .07f));
    tap(a, b, 320, 64, 7);
    if (held == 7) {
        freePreview = true;
        dx = a - x - 1040 + delta.x;
        dy = b - y - 82 + delta.y;
    }
    int k = onlyFriends ? 41 : 30;
    auto is = [&](int i) { return value[k + i].on; };
    if (button(60, a + 16, b + 496, 140, 28, "Reset view"))
        model.reset();
    if (button(61, a + 164, b + 496, 140, 28, "Reset labels"))
        model.labels();
    clip(a + 4, b + 57, 312, 435);
    model.draw(*this, a + 160, b + 266, is(1), is(2), is(3), is(4), is(5), is(6), value[k].item,
               value[k + 8].c, k + 8);
    pop();
    alpha = old;
}

void Screen::settings() {
    float a = x + 256, v = y + 16, c = a + 384;
    panel(a - 16, v, 368, 391, "Overlays & Behavior");
    toggleRow(80, a, v + 73, "Child Blur");
    toggleRow(81, a, v + 109, "Show Watermark", "Displays the oni HUD in the top-left corner");
    dropdown(83, a, v + 160, "Menu Language", {"English", "Russian"});
    dropdown(84, a, v + 226, "Active Keybinds", {"On", "Off"});
    toggleRow(82, a, v + 293, "Spectator List", "Warns you when players are spectating you");
    text(a, v + 343, "Menu Toggle Key", 12, ink(), 0, 0);
    text(a, v + 357, "Press any key to bind to Menu\nToggle", 10.5f, muted(), 0, 0);
    text(a + 334, v + 343, binding(87), 11, muted(), 1);
    if (tap(a + 220, v + 328, 116, 28))
        listen = 87;
    panel(c - 16, v, 368, 153, "System Information");
    const char *labels[] = {"Subscription Expiry", "HWID Status", "Build Version"};
    const char *details[] = {"Never (Lifetime)", "Authenticated", "v4.2.0-beta"};
    int icons[] = {0xf073, 0xf233, 0xf7d9};
    for (int i = 0; i < 3; i++) {
        float b = v + 70 + i * 30;
        icon(c + 6, b, icons[i], 10, ink());
        text(c + 18, b, labels[i], 12, ink(), 0, 0);
        text(c + 336, b, details[i], 12, ink(), 1, 0);
    }
    v += 169;
    panel(c - 16, v, 368, 375, "Background");
    const char *names[] = {"The Original", "Night Cigar", "Lighting Up", "The Arrival"};
    for (int i = 0; i < 4; i++) {
        float u = c + 172 * (i % 2), b = v + 63 + 152 * (i / 2);
        float q = hover(3400 + i, hot(u, b, 164, 144) || scene == i);
        rect(u, b, 164, 144, fade(ink(), .06f * q), 6);
        edge(u, b, 164, 144, fade(ink(), .07f + .25f * q), 6);
        float r = .5f * (i % 2), z = .5f * (i / 2);
        dl->AddImageRounded(effect.atlas, {u + 8, b + 8}, {u + 156, b + 96}, {r + .002f, z + .015f},
                            {r + .498f, z + .485f}, al(white), 4);
        rect(u + 8, b + 8, 148, 88, fade(black, .6f - .43f * q), 4);
        if (scene == i) {
            rect(u + 134, b + 12, 18, 18, ink(), 4);
            icon(u + 143, b + 21, 0xf00c, 10, back());
        }
        text(u + 8, b + 111, names[i], 12, ink(), 0, 0);
        text(u + 8, b + 130, "Click to change background", 10.3f, muted(), 0, 0);
        if (tap(u, b, 164, 144))
            choose(i);
    }
}
void Screen::configs() {
    const char *labels[] = {"Legit RP",         "Aggressive PVP", "Money Farm",       "Vehicle Control",
                            "Stealth Missions", "Rage Mode",      "Anti-Cheat Bypass"};
    const char *ago[] = {"1h", "3h", "2h", "5h", "1d", "7h", "1w"};
    for (int i = 0; i < 7; i++) {
        float a = x + 256 + (i >= 4 ? 384 : 0), b = y + 16 + 108 * (i % 4);
        panel(a - 16, b, 368, 92, nullptr);
        text(a, b + 23, labels[i], 12, loaded == i ? ink() : muted(), 0, 0);
        text(a + 311, b + 23, saved == i ? "Updated now" : std::string("Updated ") + ago[i] + " ago", 12,
             sub(), 1, 0);
        icon(a + 330, b + 23, 0xf017, 10, sub());
        if (button(130 + i * 3, a, b + 46, 106, 30, loaded == i ? "Unload" : "Load", loaded == i, 0xf019)) {
            if (loaded == i) {
                loaded = -1;
                value = unloaded;
            } else {
                if (loaded < 0)
                    unloaded = value;
                loaded = i;
                value = profiles[i];
            }
        }
        if (button(131 + i * 3, a + 115, b + 46, 106, 30, "Save", false, 0xf0c7)) {
            profiles[i] = value;
            saved = i;
            tell("Saved for this session");
        }
        if (button(132 + i * 3, a + 230, b + 46, 106, 30, published[i] ? "Private" : "Publish", false,
                   0xf0ac)) {
            published[i] = !published[i];
            tell("Local preview only");
        }
    }
}
void Screen::content() {
    float a = x + 256, b = y + 16, c = a + 384;
    switch (tab) {
    case 0:
        panel(a - 16, b, 368, 413, "Aimbot", 0);
        bar(1, a, b + 77, "FOV Radius", "°", 180);
        toggleRow(2, a, b + 124, "View FOV", "Display FOV circle on your screen");
        bar(3, a, b + 174, "Smoothing", "%");
        toggleRow(4, a, b + 220, "Enable X/Y Smoothing",
                  "Independent control for horizontal and vertical\ntracking");
        dropdown(5, a, b + 284, "Target Priority",
                 {"Closest to Crosshair", "Not closest to Crosshair", "Closest to Player"});
        toggleRow(6, a, b + 350, "Ignore Friends");
        toggleRow(7, a, b + 386, "Ignore Dead / Invisible");
        panel(c - 16, b, 368, 210, "Advanced Settings");
        dropdown(10, c, b + 72, "Hitbox Target", {"Head", "Chest", "Pelvis", "Random"});
        toggleRow(11, c, b + 139, "Magic Bullet");
        bar(12, c, b + 173, "Max Target Distance", "m", 1000);
        panel(c - 16, b + 226, 368, 130, "Triggerbot");
        rect(c + 312, b + 242, 24, 16, fade(ink(), .08f), 3);
        text(c + 324, b + 250, binding(13), 10, muted(), .5f);
        if (tap(c + 282, b + 236, 54, 30))
            listen = 13;
        dropdown(14, c, b + 299, "Hitbox Filter", {"Any Bone", "Head", "Chest", "Upper body"});
        break;
    case 1:
        panel(a - 16, b, 368, 307, "Weapon Modifications");
        toggleRow(15, a, b + 73, "No Recoil", "Removes all vertical and horizontal recoil");
        toggleRow(16, a, b + 125, "No Spread", "Removes weapon bullet spread and bloom");
        toggleRow(18, a, b + 177, "Infinite Ammo");
        toggleRow(19, a, b + 213, "No Reload", "Instantly swaps magazines");
        toggleRow(21, a, b + 265, "Rapid Fire", "Increases semi-automatic fire rate");
        panel(c - 16, b, 368, 248, "Exploits");
        toggleRow(22, c, b + 73, "Enable Damage Multiplier");
        bar(17, c, b + 109, "Damage Multiplier", "x", 10, 1);
        toggleRow(23, c, b + 155, "Explosive Ammo", "Bullets deal small AOE explosive damage");
        toggleRow(24, c, b + 207, "Fire Ammo", "Ignites targets on impact");
        break;
    case 2:
        visuals();
        break;
    case 3: {
        panel(a - 16, b, 368, 449, "Player List");
        if (button(150, a, b + 63, 164, 30, "All", !onlyFriends))
            onlyFriends = false;
        if (button(151, a + 172, b + 63, 164, 30, "Friends", onlyFriends))
            onlyFriends = true;
        const char *players[] = {"SniperElite99", "xX_Shadow_Xx", "HealerMain", "NoobMaster69",
                                 "ProGamer_TV"};
        int k = 0;
        for (int i = 0; i < 5; i++) {
            if (onlyFriends && !friendSet[i])
                continue;
            float yy = b + 109 + 68 * k++;
            edge(a, yy, 336, 52, fade(ink(), .11f), 5);
            icon(a + 17, yy + 17, 0xf005, 10, friendSet[i] ? rgb(0xffcb58) : sub());
            text(a + 30, yy + 17, players[i], 12, ink());
            text(a + 13, yy + 36, "Citizen  /  ID " + num(float(248 + i * 5)), 10, muted());
            icon(a + 315, yy + 17, 0xf0c5, 10, muted());
            if (tap(a + 301, yy, 35, 52))
                ImGui::SetClipboardText(players[i]);
            if (tap(a, yy, 300, 52))
                friendSet[i] = !friendSet[i];
        }
        if (!k)
            text(a + 168, b + 163, "No friends selected", 12, muted(), .5f);
        panel(c - 16, b, 368, 363, "List Settings");
        toggleRow(50, c, b + 73, "Watch to add",
                  "Aim at a player in front of you and click the keybind\nyou've chosen to add them to your "
                  "friend list");
        toggleRow(51, c, b + 137, "Aimbot Whitelist",
                  "Prevents aimbot from locking onto players in your\nfriend list");
        toggleRow(52, c, b + 201, "Triggerbot Whitelist");
        toggleRow(53, c, b + 237, "Friend ESP", "Renders friend ESP outlines on top of enemies");
        colour(54, c, b + 297, "Friend ESP Color", "Customize the ESP color applied\nto your friends");
        break;
    }
    case 4:
    case 8:
    case 9: {
        panel(a - 16, b, 368, 280, tab == 9 ? "Player Defense" : "Vehicle Defense");
        toggleRow(55, a, b + 73, "True Godmode", "Complete immunity to all damage types");
        toggleRow(56, a, b + 125, "Demi Godmode", "Take no physical body damage");
        toggleRow(57, a, b + 177, "Force Engine", "Deploy a parachute when falling from heights");
        text(a, b + 229, "Repair Vehicle Key", 12, ink());
        text(a, b + 248, "Press to instantly fix all vehicle\ndamage", 10.3f, muted(), 0, 0);
        text(a + 335, b + 229, binding(58), 10.7f, muted(), 1);
        if (tap(a + 260, b + 215, 76, 29))
            listen = 58;
        panel(c - 16, b, 368, 248, "Movement & Abilities");
        toggleRow(59, c, b + 73, "Parachute", "Deploy a parachute when falling from heights");
        toggleRow(60, c, b + 125, "Ramming Assist",
                  "Increases the physics mass to ram other vehicles\neasily");
        toggleRow(61, c, b + 189, "Repair Vehicle Key", "Press to instantly fix all vehicle\ndamage");
        break;
    }
    case 5:
        panel(a - 16, b, 368, 256, "Environment");
        dropdown(62, a, b + 73, "Weather", {"Default", "Cloudy", "Sunny", "Rain", "Fog"});
        bar(63, a, b + 139, "Time of Day", ":00", 23);
        toggleRow(69, a, b + 184, "Freeze Time");
        bar(64, a, b + 230, "Wind Strength", "%");
        panel(c - 16, b, 368, 216, "Map & Navigation");
        toggleRow(65, c, b + 73, "Show Minimap");
        toggleRow(66, c, b + 109, "Show Compass");
        bar(67, c, b + 143, "Map Zoom", "%", 200);
        toggleRow(68, c, b + 191, "Show Street Names");
        break;
    case 6: {
        panel(a - 16, b, 752, 547, "Scripts");
        ImGui::SetNextWindowPos({a, b + 58});
        ImGui::SetNextWindowSize({720, 418});
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(.1f, .1f, .1f, .38f));
        ImGui::Begin("##script", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove |
                         ImGuiWindowFlags_NoSavedSettings);
        ImGui::PushFont(fonts[5]);
        ImGui::InputTextMultiline("##buffer", buffer, sizeof buffer, {700, 396},
                                  ImGuiInputTextFlags_AllowTabInput);
        ImGui::PopFont();
        ImGui::End();
        ImGui::PopStyleColor();
        if (button(500, a, b + 493, 348, 34, "Execute", true))
            tell("Local editor only");
        if (button(501, a + 366, b + 493, 348, 34, "Clear"))
            buffer[0] = 0;
        break;
    }
    case 7: {
        panel(a - 16, b, 368, 249, "Teleport Engine", 71);
        bar(73, a, b + 77, "Max Jump Distance", "m");
        toggleRow(72, a, b + 124, "Safe Teleport (Collision)",
                  "Prevent teleporting inside solid objects or walls");
        toggleRow(74, a, b + 176, "Auto-crouch on landing", "Automatically crouch to reduce falling noise");
        panel(c - 16, b, 368, 313, "Saved Waypoints");
        const char *loc[] = {"Spawn A", "Sniper Nest", "Bomb Site"};
        const char *coords[] = {"142    33    -12", "994    120    45", "-450    15    88"};
        for (int i = 0; i < 3; i++) {
            float yy = b + 63 + i * 68;
            edge(c, yy, 336, 52, fade(ink(), .14f), 4);
            text(c + 12, yy + 17, loc[i], 12, ink());
            text(c + 12, yy + 36, coords[i], 10, sub());
            icon(c + 316, yy + 16, 0xf1d8, 11, muted());
            if (tap(c, yy, 336, 52))
                tell(loc[i]);
        }
        if (button(89, c, b + 267, 336, 30, "Save Current Location", false, 0xf0fe))
            tell("Saved locally");
        break;
    }
    case 10:
    case 11:
        configs();
        break;
    case 12:
        settings();
        break;
    }
}

void Screen::watermark() {
    if (chase(water, value[81].on ? 1.f : 0.f, 12) < .003f)
        return;
    float old = alpha;
    alpha *= water;
    if (held == 4) {
        hudX = std::clamp(hudX + delta.x, 0.f, W - 410.f);
        hudY = std::clamp(hudY + delta.y, 0.f, H - 46.f);
    }
    hudX = std::clamp(hudX, insetX() + 4, W - 414 - insetX());
    hudY = std::clamp(hudY, insetY() + 4, H - 50 - insetY());
    region(hudX - 4, hudY - 4, 418, 54);
    tap(hudX, hudY, 410, 46, 4);
    float a = hudX, b = hudY + 22;
    rect(a, b - 20, 408, 40, fade(back(), .88f), 20);
    profile(a, b - 22, 44);
    const char *labels[] = {"PING", "FPS", "TPS"};
    int icons[] = {0xf57d, 0xf0e7, 0xf017};
    for (int i = 0; i < 3; i++) {
        float u = a + 86 + 116 * i, v = (i == 0   ? 55 + 5 * sinf(time * 1.6f)
                                         : i == 1 ? ImGui::GetIO().Framerate
                                                  : 80 + 4 * cosf(time * 1.8f));
        dot(u, b, 24, fade(black, .5f));
        dot(u, b, 21, back());
        ring(u, b, 21, fade(ink(), .1f));
        dl->PathArcTo({u, b}, 21, -pi * .5f, -pi * .5f + 6.28f * sat(v / (i == 0 ? 60 : 144)), 48);
        dl->PathStroke(al(ink()), 0, 1.8f);
        text(u, b, num(v), 10, ink(), .5f);
        icon(u + 39, b, icons[i], 11, muted());
        text(u + 52, b, labels[i], 10, ink());
    }
    alpha = old;
}
void Screen::draw() {
    begin();
    if (time < 4.2f && (press || ImGui::IsKeyPressed(ImGuiKey_Space))) {
        time = 4.7f;
        press = false;
    }
    if (time < 4.16f) {
        region(0, 0, W, H);
        rect(0, 0, W, H, mix(black, rgb(0x0c0c0c), smooth((time - .35f) / 1.2f)));
        alpha = smooth((time - 1.07f) / .72f) * smooth((4.16f - time) / .16f);
        logo(869, 540, 80, white);
        text(949, 528, "Sopranos", 33, white, 0, 2);
        text(949, 565, "oni", 11, muted(), 0, 0);
        return;
    }
    if (tab != 6 && can && listen < 0 && popup == Popup::none &&
        ImGui::IsKeyPressed(value[87].key ? ImGuiKey(value[87].key) : ImGuiKey_Insert, false))
        hidden = !hidden;
    if (can && popup == Popup::none && listen < 0 && tab != 6)
        for (int i = 0; i < 87; i++) {
            auto &v = value[i];
            if (!v.key)
                continue;
            if (v.hold)
                v.on = ImGui::IsKeyDown(ImGuiKey(v.key));
            else if (ImGui::IsKeyPressed(ImGuiKey(v.key), false))
                v.on = !v.on;
        }
    watermark();
    move(1024, 704);
    if (freePreview && held == 1) {
        dx -= delta.x;
        dy -= delta.y;
    }
    float f = smooth((time - 4.16f) / .52f) * chase(hide, hidden ? 0.f : 1.f, 16);
    if (f < .001f)
        return;
    alpha = f;
    region(x, y, 1024, 704);
    dl->AddImageRounded(effect.film, {x, y}, {x + 1024, y + 704}, {0, 0}, {1, 1}, al(white), 15);
    rect(x, y, 1024, 704, light ? IM_COL32(203, 203, 205, 217) : IM_COL32(12, 12, 14, 181), 15);
    edge(x, y, 1024, 704, fade(black, .31f), 15);
    navigation();
    chase(blend, 1, 7);
    chase(fadeIn, 1, 12);
    alpha = f * fadeIn;
    clip(x + 225, y + 1, 798, 702);
    float yy = y;
    y += 14 * (1 - fadeIn);
    content();
    y = yy;
    pop();
    alpha = f;
    preview();
    if (popup == Popup::none && can) {
        tap(x, y, 1024, 22, 1);
        tap(x + 1, y + 22, 221, 53, 1);
        if (tab != 6)
            tap(x + 225, y + 32, 798, 670, 1);
    }
    floating();
    toast();
}
} // namespace studio
