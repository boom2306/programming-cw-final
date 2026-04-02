#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

const string PSK = "MY_SECRET_KEY";

string xorCipher(string data, string key) {
    string result = data;
    for (int i = 0; i < data.length(); i++) {
        result[i] = data[i] ^ key[i % key.length()];
    }
    return result;
}

int main() {
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr); 

    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == -1) {
        cout << "Could not connect to server." << endl;
        return 1;
    }

    string username, password;
    cout << "Enter username: ";
    getline(cin, username);
    cout << "Enter password: ";
    getline(cin, password);

    string credentials = username + " " + password;

    string encryptedAuth = xorCipher(credentials, PSK);
    send(clientSocket, encryptedAuth.c_str(), encryptedAuth.length(), 0);

    char buffer[1024] = {0};
    recv(clientSocket, buffer, sizeof(buffer), 0);
    string response = xorCipher(string(buffer), PSK);

    if (response != "AUTH_SUCCESS") {
        cout << "Authentication failed. Invalid username or password." << endl;
        return 1;
    }

    cout << "Login successful! You are securely connected." << endl;
    cout << "Available commands: ls, read, write, delete" << endl;

    string command;
    while (true) {
        cout << "> ";
        getline(cin, command);
        if (command == "exit") break;

        string secureMsg = xorCipher(command, PSK);
        send(clientSocket, secureMsg.c_str(), secureMsg.length(), 0);

        memset(buffer, 0, sizeof(buffer));
        recv(clientSocket, buffer, sizeof(buffer), 0);
        
        string serverReply = xorCipher(string(buffer), PSK);
        cout << "Server: " << serverReply << endl;
    }

    close(clientSocket);
    return 0;
}
