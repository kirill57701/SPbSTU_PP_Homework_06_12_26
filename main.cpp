#include <winsock2.h>
#include <fstream>
#pragma comment(lib, "ws2_32.lib")

int main() {
  WSADATA wsa;
  WSAStartup(MAKEWORD(2, 2), &wsa);

  SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  connect(s, (sockaddr*)&addr, sizeof(addr));

  std::ofstream file("received.txt", std::ios::binary);

  char buffer[4096];
  int n;

  while ((n = recv(s, buffer, sizeof(buffer), 0)) > 0)
      file.write(buffer, n);

  file.close();
  closesocket(s);
  WSACleanup();

  return 0;
}
