#include "core/Application.h"
#include "core/Input.h"

int main(int argc, char* argv[]) {
    Guardian::Application app("Guardian Engine", 1280, 720);
    app.Run();
    return 0;
}
