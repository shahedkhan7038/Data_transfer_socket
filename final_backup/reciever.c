/*
Author		: Durrani Shahid Khan
Date		: 15/08/2023
Description : Use to recieve the data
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
#include<sys/statvfs.h>
#include<signal.h>
#include<sys/time.h>

//#define SERVER_IP "0.0.0.0" 
#define SERVER_IP "192.168.22.148"
#define SERVER_PORT 6623

//file related variables
int fd; 		//file descriptor
int ret;
char str2[100];
float file_size;
int count = 0;
int progress = 1;
#define REM_SIZE 50

//socket related variables
int cli_fd;
struct sockaddr_in client;
socklen_t len;
char str[4096];

//to calculate time taken by program
struct timeval start_time, end_time;
double total_time;


void sig_handler(int signum)
{
	close(fd);
	close(cli_fd);
	perror("transmission canceled: ");
	_exit(0);
}

int main()
{
	signal(SIGINT,sig_handler);

	// take the start time
	gettimeofday(&start_time,NULL);
	
	//calculating available size in our partition
	//char *path = __FILE__;
	char path[FILENAME_MAX];
	if(getcwd(path,sizeof(path)) == NULL)
	{
		perror("error geting available info: ");
	}
	struct statvfs buf;
	memset(&buf,0,sizeof(buf));
	ret = statvfs(path,&buf);
	if(ret<0)
	{
		perror("error while getting available size kindly check on your own :");
	}
	unsigned long size_of_block = buf.f_bsize;
	unsigned long no_of_block = buf.f_bavail;
	double size_MB = (size_of_block*no_of_block)/(1024*1024);
	double size_GB = (size_MB)/1024;
	printf("available size = %.2f\n",size_MB);




	//4.client socket
	cli_fd = socket(AF_INET,SOCK_STREAM,0);
	if(cli_fd < 0)
	{
		perror("socket creation failed : ");
		_exit(0);
	}

	//5.connect socket
	memset(&client,0,sizeof(client));
	client.sin_family = AF_INET;
	client.sin_port = htons(SERVER_PORT);
	inet_aton(SERVER_IP,&client.sin_addr);
	len = sizeof(client);
	ret = connect(cli_fd,(struct sockaddr *)&client,len);
	if(ret < 0)
	{
		perror("connection with sender failed : ");
		close(cli_fd);
		_exit(0);
	}
	

	//8.read from server
										//reading file size 
	ret = read(cli_fd,&file_size,sizeof(float));
	if(ret<0)
	{
		perror("file size not recieved :");
	}
	if((file_size+REM_SIZE)>size_MB)
	{
		printf("INSUFFICIENT MEMORY: \n");
		printf("file size	   = %.2f MB\n",file_size);
		printf("available size = %.2f MB\n",size_MB);
		close(cli_fd);
		_exit(0);

	}
//	int size_4kb_1_percent = file_size 	
	#define size (((int)file_size*1024)/(100*4))

	//read the filename from sender and create file for that name
	read(cli_fd,str2,100);
	fd =open(str2,O_WRONLY|O_CREAT,0777);
	if(fd<0)
	{
		perror("file creation failed : ");
		close(cli_fd);
		_exit(0);
	}
	printf("connected to sender\n");

	size_t read_cnt = 0;
	while((read_cnt = read(cli_fd,str,4096)) > 0)
	{
		write(fd,str,read_cnt);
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


//	perror("error ");	
	printf("\nRecieved Successfully!!!\n");

	close(fd);
	
	//14.close client fd
	close(cli_fd);
	
	//take the end time of program
	gettimeofday(&end_time,NULL);
	total_time = (end_time.tv_sec - start_time.tv_sec) + (double)(end_time.tv_usec - start_time.tv_usec) / 1000000;

	printf("total time = %.2f sec\ndata transfer speed = %.2f Mbps\n",total_time,file_size/total_time);
	
	return 0;
}
