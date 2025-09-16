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

void sigint_handler(int) { stop_flag = true; }

int main() {
    signal(SIGINT, sigint_handler);

    print_banner();
    std::cout << Colors::CYAN << "Available tunnels:" << Colors::RESET << "\n";
    std::cout << "[0] Cloudflared\n[1] Localtunnel\n[2] Localhost.run\n";
    std::cout << Colors::YELLOW << "Which tunnel should be used ?: " << Colors::RESET;

    std::string choice;
    std::getline(std::cin, choice);

    std::cout << "\n\n" << Colors::GREEN << "[*] Getting server available port..." << Colors::RESET << "\n";
    int port = get_available_port();
    std::cout << Colors::GREEN << "[*] Found server port: " << port << Colors::RESET << "\n";

    std::thread server_thread(launch_server, port, std::ref(stop_flag));
    std::this_thread::sleep_for(std::chrono::seconds(1));

    std::string cmd, regex_str;
    if(choice == "0") {
        regex_str = "https://[^\\s]+\\.trycloudflare\\.com";
        cmd = "cloudflared tunnel --url http://localhost:" + std::to_string(port) + "2&>1";
    } else if(choice == "1") {
        regex_str = "https://[^\\s]+\\.loca\\.lt";
        cmd = "lt --port " + std::to_string(port);
    } else if(choice == "2") {
        regex_str = "https://[^\\s]+\\.lhr\\.life";
        cmd = "ssh -T -o StrictHostKeyChecking=no -R 80:localhost:" + std::to_string(port) + " localhost.run";
    } else {
        std::cerr << Colors::RED << "[!] Unknown tunnel type" << Colors::RESET << "\n";
        stop_flag = true;
    }

    std::thread tunnel_thread;
    if(!stop_flag) tunnel_thread = std::thread(launch_tunnel_generic, cmd, regex_str, std::ref(stop_flag));

    while(!stop_flag) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    if(server_thread.joinable()) server_thread.join();
    if(tunnel_thread.joinable()) tunnel_thread.join();
    std::cout << Colors::RED << "[*] Exiting." << Colors::RESET << "\n";
}
