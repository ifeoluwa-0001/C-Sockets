#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ws2tcpip.h>
#include <winsock2.h>

#define MESSAGE_BYTE_LEN 1024

int main(int argc, char *argv[]){

  /* client side */

  char ip_address_in[16];
  char port_number_in[2];

  printf("Enter IP address: ");
  scanf("%s", ip_address_in);

  printf("Enter port number: ");
  scanf("%s", port_number_in);

  int short port_number = atoi(port_number_in);
  WSADATA wsa_data;
  WORD version_requested = MAKEWORD(2, 2);

  if(WSAStartup(version_requested, &wsa_data) != 0){
    printf("winsock DLL not found-----<Error code>: %d\n, WSAGetLastError()");
    WSACleanup();
    return -1;
  } else {
    printf("winsock DLL loaded.\n");
  };

  int socket_status = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

  if(socket_status == INVALID_SOCKET){
    printf("socket failed-----<Error code>: %d\n", WSAGetLastError());
    WSACleanup();
    return -1;
  } else {
    printf("Socket initialization successfull.\n");
  };

  struct sockaddr_in serv_addr;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(port_number);
  serv_addr.sin_addr.s_addr = inet_addr(ip_address_in);

  while(serv_addr.sin_addr.s_addr == INADDR_NONE){
    printf("Enter a valid ip address in the format: xxx.xxx.xxx.xxx  ");
    scanf("%s", ip_address_in);

    serv_addr.sin_addr.s_addr = inet_addr(ip_address_in);
  };

  if(serv_addr.sin_addr.s_addr == INADDR_NONE){
    printf("inet_addr failed: %d\n");
    WSACleanup();
    return -1;
  } else {
    printf("..........\n");
  };

  int connection_status = connect(socket_status, (SOCKADDR*) &serv_addr, sizeof(serv_addr));
  if(connection_status == SOCKET_ERROR){
    printf("connect failed. ERROR CODE %d\n", WSAGetLastError());
    WSACleanup();
    return -1;
  } else {
    printf("connection successfull\n");
  };

  printf("\n\n\n\n\n");

  /***Communicate***/
  char buf[MESSAGE_BYTE_LEN];
  int byte_count = recv(socket_status, buf, MESSAGE_BYTE_LEN, 0);

  if(byte_count == SOCKET_ERROR){
    printf("recv error: ERROR CODE %d\n", WSAGetLastError());
    return -1;
  } else {
    puts("server:\n");
    printf("%s\n", buf);
  };

  byte_count = 0;
  char mymsg[64];
  printf("Enter your message:\n");
  scanf("%s", mymsg);
  byte_count = send(socket_status, mymsg, 64, 0);
  if(byte_count == SOCKET_ERROR){
    printf("send error: ERROR CODE %d\n", WSAGetLastError());
  } else {
    printf("message sent.\n");
  };

  closesocket(socket_status);
  WSACleanup();

  return 0;

}
