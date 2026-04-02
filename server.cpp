#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <thread>
#include <fstream>
#include <sstream>

using namespace std;

const string PSK = "MY_SECRET_KEY";

string xorCipher(string data, string key) {
    string result = data;
    for (int i = 0; i < data.length(); i++) {
        result[i] = data[i] ^ key[i % key.length()]; 
    }
    return result;
}

int authenticateUser(string clientCredentials) {
    string inputUser, inputPass;
    stringstream ss(clientCredentials);
    ss >> inputUser >> inputPass;

    ifstream file("users.txt");
    if (!file.is_open()) {
        cout << "SERVER ERROR: Could not find the users file." << endl;
        return 0;
    }

    string fileUser, filePass;
    int fileLevel;

    while (file >> fileUser >> filePass >> fileLevel) {
        if (inputUser == fileUser && inputPass == filePass) {
            file.close();
            return fileLevel;
        }
    }

    file.close();
    return 0; 
}

void handleClient(int clientSocket) {
    char buffer[1024] = {0};
    
    recv(clientSocket, buffer, sizeof(buffer), 0);
    string decryptedCredentials = xorCipher(string(buffer), PSK);

    int userLevel = authenticateUser(decryptedCredentials);

    if (userLevel > 0) {
        cout << "A user logged in successfully with Access Level: " << userLevel << endl;
        string successMsg = xorCipher("AUTH_SUCCESS", PSK);
        send(clientSocket, successMsg.c_str(), successMsg.length(), 0);
    } else {
        cout << "Failed login attempt. Invalid username or password." << endl;
        string failMsg = xorCipher("AUTH_FAIL", PSK);
        send(clientSocket, failMsg.c_str(), failMsg.length(), 0);
        close(clientSocket);
        return;
    }

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
        
        if (bytesReceived <= 0) {
            cout << "A user disconnected." << endl;
            break; 
        }

        string command = xorCipher(string(buffer), PSK);
        string response = "";

        if (command == "ls" || command == "read") {
            response = "Executed " + command;
        } 
        else if (command == "write") {
            if (userLevel >= 2) {
                response = "File written/edited.";
            } else {
                response = "You do not have the required level to edit files.";
            }
        } 
        else if (command == "delete") {
            if (userLevel == 3) {
                response = "File deleted.";
            } else {
                response = "You do not have the required level to delete.";
            }
        } 
        else {
            response = "Unknown command. Try ls, read, write, or delete.";
        }

        string encryptedResponse = xorCipher(response, PSK);
        send(clientSocket, encryptedResponse.c_str(), encryptedResponse.length(), 0);
    }

    close(clientSocket);
}

int main() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));
    listen(serverSocket, 10);
    cout << "Secure Server Online..." << endl;

    while (true) {
        int clientSocket = accept(serverSocket, nullptr, nullptr);
        thread newClientThread(handleClient, clientSocket);
        newClientThread.detach(); 
    }

    close(serverSocket);
    return 0;
}
