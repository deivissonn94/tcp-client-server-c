# TCP Client-Server em C

Projeto desenvolvido para estudar, na prática, o funcionamento da comunicação em rede utilizando **sockets TCP na linguagem C**.

O projeto implementa uma comunicação bidirecional entre duas máquinas com sistemas operacionais diferentes:

- **Cliente:** Windows, utilizando a API Winsock.
- **Servidor:** Linux (Ubuntu Server), utilizando sockets POSIX.

## Objetivo

O principal objetivo deste projeto é compreender como aplicações cliente e servidor se comunicam através de uma rede utilizando o protocolo TCP.

A proposta é estudar os conceitos de baixo nível envolvidos na comunicação, incluindo:

- Criação de sockets.
- Endereçamento IPv4.
- Portas TCP.
- Associação de um socket a uma porta com `bind()`.
- Escuta de conexões com `listen()`.
- Aceitação de clientes com `accept()`.
- Estabelecimento de conexão com `connect()`.
- Envio de bytes com `send()`.
- Recebimento de bytes com `recv()`.
- Comunicação bidirecional entre cliente e servidor.
- Diferenças entre a API de sockets do Linux e a Winsock do Windows.

## Funcionamento atual

Atualmente, o projeto permite que um cliente executado no Windows estabeleça uma conexão TCP com um servidor executado no Linux.

O fluxo atual é:

```text
Windows - Cliente                    Linux - Servidor

socket()                             socket()
   |                                    |
   |                                  bind()
   |                                    |
   |                                 listen()
   |                                    |
connect() -------------------------> accept()
   |                                    |
   |                                    |
send() ----------------------------> recv()
   |                                    |
   |                                    |
recv() <---------------------------- send()
