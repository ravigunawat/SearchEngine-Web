#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

using namespace std;

int main() {

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in address{};
    int opt = 1;
    int addrlen = sizeof(address);

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(18080);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        return 1;
    }

    cout << "Server running at http://localhost:18080\n";

    while (true) {

        int client = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
        if (client < 0) continue;

        char buffer[4096];
        int bytesRead = recv(client, buffer, sizeof(buffer) - 1, 0);

        if (bytesRead > 0) {
            buffer[bytesRead] = '\0';
            string request(buffer);

            cout << "Request:\n" << request << endl;

            string responseBody = "{ \"results\": [\"Machine learning search models\", \"Modern search engine architecture\", \"Search engine using Trie\", \"Custom search project\", \"Google search engine\"] }";

            string response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: application/json\r\n"
                "Access-Control-Allow-Origin: *\r\n"
                "Content-Length: " + to_string(responseBody.length()) + "\r\n"
                "\r\n" +
                responseBody;

            send(client, response.c_str(), response.length(), 0);
        }

        close(client);
    }

    return 0;
}
