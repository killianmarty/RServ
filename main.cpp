#include <iostream>
#include <thread>
#include <atomic>
#include <csignal>
#include "utils.cpp"
#include "display.cpp"
#include "server.cpp"
#include "tunnel.cpp"
#include "colors.cpp"

std::atomic<bool> stop_flag(false);

void sigint_handler(int) {
    stop_flag = true;
}

int main() {

    signal(SIGINT, sigint_handler);

    print_banner();
    std::cout << Colors::CYAN << "Available tunnels:" << Colors::RESET << "\n";
    std::cout << "[0] Cloudflared\n" << "[1] Localtunnel\n" << "[2] Localhost.run\n";

    std::string choice;
    std::cout << Colors::YELLOW << "Which tunnel should be used ?: " << Colors::RESET;
    std::getline(std::cin, choice);
    std::cout << "\n\n";

    std::cout << Colors::GREEN << "[*] Getting server available port..." << Colors::RESET << "\n";

    int port = get_available_port();
    std::cout << Colors::GREEN << "[*] Found server port: " << port << Colors::RESET << "\n";



    // Launch the server
    std::thread server_thread(launch_server, port, std::ref(stop_flag));
    std::this_thread::sleep_for(std::chrono::seconds(1));

    //Launch the tunnel
    std::thread tunnel_thread(launch_tunnel, std::stoi(choice), port, std::ref(stop_flag));



    while(!stop_flag) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    if(server_thread.joinable()) server_thread.join();
    if(tunnel_thread.joinable()) tunnel_thread.join();

    std::cout << Colors::RED << "[*] Exiting." << Colors::RESET << "\n";

    return 0;
    
}
