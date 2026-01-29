/*
Author 		 : Durrani Shahid Khan
Date		 : 14/08/2023
Description: : Used to send the data 
*/
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<netinet/ip.h>
#include<sys/socket.h>
#include<sys/un.h>
#include<arpa/inet.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<signal.h>
#include<time.h>
#include<sys/time.h>

#define SERVER_IP "0.0.0.0" 
#define SERVER_PORT 6623

//file related variables
int fd;			//file descriptor of file to copy
char str2[100];
int count=0;		//to show the status of file
int progress=1;	//to show the status of file transferred

//socket related variables
char str[4096];
int ret;
int serv_fd,cli_fd;
struct sockaddr_in serv,client;
socklen_t len;

//to calculate time taken by program
struct timeval start_time, end_time;
double total_time;


void sig_handler(int signum)
{
	close(fd);
	close(cli_fd);
	shutdown(serv_fd,SHUT_RDWR);
	perror("transmission cancelled :");
	_exit(0);
}

int main(int argc,char *argv[])
{
	signal(SIGINT,sig_handler);

	if(argc!=2)
	{
		printf("give file name while executing this like <executable> <filename> \n");
		exit(0);
	}


	//variables related to file info
	struct stat statbuf;
	memset(&statbuf,0,sizeof(statbuf));

	//taking the file information such as its size and name	
	stat(argv[1],&statbuf);
	float size_MB = statbuf.st_size*1.0/(1024*1024); //on reciver side we've check available size ...not yet done
//	int size_4KB_1percent = (int )size_MB * 1024 / (100 * 4); 
//	float size = 2096;
	#define size (((int)size_MB * 1024)/(100 * 4))
//	printf("size = %d\n",size);

	//code to take the file name	
	char *slash = strrchr(argv[1],'/');
	char *filename = slash?(slash+1):argv[1];
	strcpy(str2,filename);

	printf("file name : %s\n",str2);											//need to remove this just for testing used 
	printf("file size : %.2f MB\n",size_MB);									//need to remove this just for testing used 


	//1.server socket
	serv_fd = socket(AF_INET,SOCK_STREAM,0);
	if(serv_fd < 0)
	{
		perror("socket creation failed : ");
		_exit(0);
	}


	//2.bind server
	memset(&serv,0,sizeof(serv));
	serv.sin_family = AF_INET;
	serv.sin_port = htons(SERVER_PORT);
	inet_aton(SERVER_IP,&serv.sin_addr);
	ret = bind(serv_fd,(struct sockaddr *)&serv,sizeof(serv));
	if(ret < 0)
	{
		perror("bind failed : ");
		shutdown(serv_fd,SHUT_RDWR);
		_exit(0);
	}


	//3.listen server
	ret = listen(serv_fd,5);
	if(ret < 0)
	{
		perror("listen failed : ");
		shutdown(serv_fd,SHUT_RDWR);
		_exit(0);
	}
	
	printf("waiting for reciever to connect ........\n");

	//6.accept client
	memset(&client,0,sizeof(client));
	len = sizeof(client);
	cli_fd = accept(serv_fd,(struct sockaddr *)&client,&len);
	if(cli_fd < 0)
	{
		perror("accepting reciever/client failed : ");
		close(cli_fd);
		shutdown(serv_fd,SHUT_RDWR);
		_exit(0);
	}

	printf("!!!!!!connected!!!!!!\n");
	// take the start time
	gettimeofday(&start_time,NULL);

	//open file and copy the data to buffer to send it over network
	fd = open(argv[1],O_RDONLY);
	if(fd < 0)
	{
		perror("failed to open file : ");
		close(cli_fd);
		shutdown(serv_fd,SHUT_RDWR);
		_exit(0);
	}

	//7.write to client
						//sending file size
	ret = write(cli_fd,&size_MB,sizeof(float));
	if(ret < 0)
	{
		perror("sending file size failed kindly check on reciever side: ");
	}
	
/*	
	ret = send(serv_fd,size_MB,sizeof(float),0);
	if(ret < 0)
	{
		perror("sending file size filed kindly check on reciever side: ");
	}
	*/
	ret = write(cli_fd,str2,100);  //sending file name 
	if(ret < 0)
	{
		perror("sending filename failed : ");
		close(cli_fd);
		shutdown(serv_fd,SHUT_RDWR);
		_exit(0);
	}
		
	//read data from file
	size_t read_cnt = 0;
	while((read_cnt = read(fd,str,4096)) > 0)
	{
		write(cli_fd,str,read_cnt);
		memset(str,0,4096);
		count++;
		if(count == size)
		{
			count = 0;
			printf("progress = %d %%",progress++);
			fflush(stdout);
			printf("\r");
		}
	}

	//close the file
	close (fd);

	printf("\nSend successfully!!!\n");

	
	//11.close client socket
	close(cli_fd);

	//12.shutdown server
	shutdown(serv_fd,SHUT_RDWR);
	
	//take the end time of program
	gettimeofday(&end_time,NULL);
	total_time = (end_time.tv_sec - start_time.tv_sec) + (double)(end_time.tv_usec - start_time.tv_usec) / 1000000;

	printf("total time = %.2f sec\ndata transfer speed = %.2f Mbps\n",total_time,size_MB/total_time);

	
	return 0;
}
