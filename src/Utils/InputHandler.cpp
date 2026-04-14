#include "InputHandler.hpp"
#include <iostream>

// Define available commands
const std::map<char, std::string> InputHandler::commands = {
    {'p', "Pause/Resume simulation"},
    {'q', "Quit simulation"},
    {'r', "Reset robot position"},
    {'+', "Increase target speed"},
    {'-', "Decrease target speed"},
    {'w', "Add waypoint ahead"},
    {'s', "Emergency stop"},
    {'h', "Show help"},
    {'l', "Toggle log level"},
    {'c', "Clear screen"},
    {'1', "Speed Kp +0.1"},
    {'2', "Speed Kp -0.1"},
    {'3', "Speed Ki +0.01"},
    {'4', "Speed Ki -0.01"},
    {'5', "Speed Kd +0.01"},
    {'6', "Speed Kd -0.01"},
    {'7', "Heading Kp +0.1"},
    {'8', "Heading Kp -0.1"},
    {'9', "Show PID gains"},
    {'t', "Toggle trajectory recording"},
    {'x', "Show trajectory stats"},
    {'m', "Cycle operating mode"}
};

bool InputHandler::keyPressed() {
#ifdef _WIN32
    return _kbhit() != 0;
#else
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return true;
    }
    return false;
#endif
}

char InputHandler::getKey() {
#ifdef _WIN32
    if (_kbhit()) {
        return static_cast<char>(_getch());
    }
    return 0;
#else
    struct termios oldt, newt;
    char ch = 0;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = static_cast<char>(getchar());

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return (ch == EOF) ? 0 : ch;
#endif
}

void InputHandler::showCommands() {
    std::cout << "\n\033[1;36m=== Interactive Controls ===\033[0m\n";
    for (const auto& [key, description] : commands) {
        std::cout << "  \033[1;33m[" << key << "]\033[0m - " << description << "\n";
    }
    std::cout << "\033[1;36m============================\033[0m\n\n";
}

std::string InputHandler::getCommandDescription(char key) {
    auto it = commands.find(key);
    if (it != commands.end()) {
        return it->second;
    }
    return "Unknown command";
}
