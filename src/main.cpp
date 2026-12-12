#include "engine/Engine.h"

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    Engine engine;
    if (!engine.initialize("Mushroom Engine - Prototype", 1280, 720)) return 1;
    engine.run();
    return 0;
}
