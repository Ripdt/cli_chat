# Local CLI Chat

This is an exercise using sockets and threads to implement a local two-way CLI chat using UDP.

## How to compile

```shell
gcc main.c -o chat
```

## How to use

```shell
./chat my_port peer_port
```

Where ```my_port``` is the port used to receive the messages and ```peer_port``` is the destination. Example:

> One side
```shell
./chat 8080 8081
```

> Other side
```shell
./chat 8081 8080
```

Use the command `/q` to leave the chat properly. If done, the other side will receive the message _"left the chat"_ in red. Of course, you can use Ctrl+C if you want the other side to speak alone. 

> 14 fev 2026
