#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string.h>

int main()
{

    WSADATA wsa;

    int iniciando_wsa = WSAStartup(MAKEWORD(2, 2), &wsa);

    if (iniciando_wsa != 0)
    {

        printf("Erro ao inicializar a Winsock\n");
        return 1;
    }

    printf("Winsock inicializada com sucesso!\n");

    SOCKET socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_fd == INVALID_SOCKET)
    {

        printf("Erro ao criar socket: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    printf("Socket criado com sucesso!\n");

    struct sockaddr_in endereco;

    endereco.sin_family = AF_INET;
    endereco.sin_port = htons(8080);
    endereco.sin_addr.s_addr = inet_addr("192.168.2.114");

    int conectar = connect(socket_fd, (struct sockaddr *)&endereco, sizeof(endereco));

    if (conectar == SOCKET_ERROR)
    {

        printf("Erro ao conectar: %d\n", WSAGetLastError());
        closesocket(socket_fd);
        WSACleanup();
        return 1;
    }

    printf("Conectado ao servidor!\n");

    char mensagem[] = "Ola sou o windowns";

    int bytes_enviados = send(socket_fd, mensagem, strlen(mensagem), 0);

    if (bytes_enviados == SOCKET_ERROR)
    {

        printf("Erro ao enviar dados: %d\n", WSAGetLastError());

        closesocket(socket_fd);
        WSACleanup();

        return 1;
    }

    printf("%d bytes enviados!\n", bytes_enviados);

    char buffer[1024];

    int bytes_recebidos = recv(socket_fd,buffer,sizeof(buffer) - 1,0);

    if(bytes_recebidos == SOCKET_ERROR){

         printf("Erro ao receber dados: %d\n", WSAGetLastError());

    }else if(bytes_recebidos == 0){

        printf("Servidor encerrou a conexao.\n");
    }else{

        buffer[bytes_recebidos] = '\0';

        printf("Recebi %d bytes\n", bytes_recebidos);
        printf("Mensagem do servidor: %s\n", buffer);
    }

    closesocket(socket_fd);
    WSACleanup();

    return 0;
}