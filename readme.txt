****************How to use this file transfer code***********************

1. Sender and reciever must be connected in same network(it can be same wifi, mobile hotspot or ethernet).
2. In the sender(server) code (sender.c) you don't have to do any changes just run like "./sender <file_path>"
3. In the sender(server) write "ifconfig" in terminal and take it's ip address of wlo and put this ip in the reciever(client) ip (line no.24) in reciever.c 
4. compile the reciever code(gcc -o reciever reciever.c) and simply run like "./reciever"
5. File transfer will take place if you did everything right (and you'll get almost 3MBps speed)



6. suppose you want to cancel the data transfer then press :  ctrl+c
7. You can transfer the file within same system also but you have to use "0.0.0.0" or "127.0.0.1" ip in reciever.c then compile it and use



Note: Code can get modified in future.

Bug :
1. At the reciever side file progress is showing inaccurate value need to correct. 


!!!!!!Thank You!!!!!!!
