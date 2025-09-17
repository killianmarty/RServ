#pragma once
#include <thread>
#include <atomic>
#include <chrono>
#include <sys/wait.h>
#include <csignal>
#include <unistd.h>
#include <iostream>
#include "colors.cpp"


void launch_server(int port, std::atomic<bool> &stop_flag) {

    pid_t pid = fork();

    if(pid == 0) {

        std::string portstr = std::to_string(port);
        execlp("python3", "python3", "-m", "http.server", portstr.c_str(), "--bind", "0.0.0.0", nullptr);
        exit(1);

    } else if(pid > 0) {

        std::cout << Colors::GREEN << "[*] Server is running." << Colors::RESET << "\n";

        while(!stop_flag) {

            int status;
            pid_t r = waitpid(pid, &status, WNOHANG);
            if(r == pid) break;
            std::this_thread::sleep_for(std::chrono::milliseconds(200));

        }

        kill(pid, SIGTERM);
        waitpid(pid, nullptr, 0);

        std::cout << Colors::RED << "[*] Server stopped." << Colors::RESET << "\n";

    }
}
