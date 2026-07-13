#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main()
{

    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_fd == -1)
    {

        perror("Erro ao criar socket");
        return 1;
    }

    struct sockaddr_in endereco;

    endereco.sin_family = AF_INET;
    endereco.sin_port = htons(8080);
    //inet_pton(AF_INET, "192.168.2.114", &endereco.sin_addr); esse detina um ip especifico
    endereco.sin_addr.s_addr = INADDR_ANY;

    int bind_fd = bind(socket_fd, (struct sockaddr *)&endereco, sizeof(endereco));
    if (bind_fd == -1)
    {
        perror("Erro no bind");
        close(socket_fd);
        return 1;
    }

    printf("Socket associado à porta 8080!\n");

    if (listen(socket_fd, 5) == -1)
    {

        perror("Erro no listen");
        close(socket_fd);
        return 1;
    }

    printf("Servidor escutando na porta 8080...\n");

    int cliente_fd = accept(socket_fd, NULL, NULL);

    if (cliente_fd == -1)
    {

        perror("Erro no accept");
        close(socket_fd);
        return 1;
    }

    printf("Cliente conectado!\n");
    printf("Socket servidor: %d\n", socket_fd);
    printf("Socket cliente: %d\n", cliente_fd);

    char buffer[1024];

    ssize_t bytes_recebidos = recv(cliente_fd,buffer,sizeof(buffer)-1,0);

    if(bytes_recebidos == -1){

        perror("Erro ao receber dados");
    }else if(bytes_recebidos == 0){

        printf("Cliente encerrou a conexao.\n");
    }else{

        buffer[bytes_recebidos] = '\0';

        printf("Recebi %zd bytes\n", bytes_recebidos);
        printf("Mensagem: %s\n", buffer);

        char mensagem_enviada []= "ola ,windowns !";

        ssize_t bytes_enviados = send(cliente_fd,mensagem_enviada,strlen(mensagem_enviada),0);

        if(bytes_enviados == -1){

            perror("Erro ao enviar resposta");
        }else{

            printf("Resposta enviada: %zd bytes\n", bytes_enviados);
        }
    }

    close(cliente_fd);
    close(socket_fd);


    return 0;
}