/* 
 * udpserver.c - A simple UDP echo server 
 * usage: udpserver <port>
 */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <dirent.h> 
#include <sys/types.h> 
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFSIZE 1024



/*
 * error - wrapper for perror
 */
void error(char *msg) {
  perror(msg);
  exit(1);
}

int main(int argc, char **argv) {
  int sockfd; /* socket */
  int portno; /* port to listen on */
  int clientlen; /* byte size of client's address */
  struct sockaddr_in serveraddr; /* server's addr */
  struct sockaddr_in clientaddr; /* client addr */
  struct hostent *hostp; /* client host info */
  char buf[BUFSIZE]; /* message buf */
  char *hostaddrp; /* dotted decimal host addr string */
  int optval; /* flag value for setsockopt */
  int n; /* message byte size */

  /* 
   * check command line arguments 
   */
  if (argc != 2) {
    fprintf(stderr, "usage: %s <port>\n", argv[0]);
    exit(1);
  }
  portno = atoi(argv[1]);

  /* 
   * socket: create the parent socket 
   */
  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) 
    error("ERROR opening socket");

  /* setsockopt: Handy debugging trick that lets 
   * us rerun the server immediately after we kill it; 
   * otherwise we have to wait about 20 secs. 
   * Eliminates "ERROR on binding: Address already in use" error. 
   */
  optval = 1;
  setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, 
	     (const void *)&optval , sizeof(int));

  /*
   * build the server's Internet address
   */
  bzero((char *) &serveraddr, sizeof(serveraddr));
  serveraddr.sin_family = AF_INET;
  serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);
  serveraddr.sin_port = htons((unsigned short)portno);

  /* 
   * bind: associate the parent socket with a port 
   */
  if (bind(sockfd, (struct sockaddr *) &serveraddr, 
	   sizeof(serveraddr)) < 0) 
    error("ERROR on binding");

  /* 
   * main loop: wait for a datagram, then echo it
   */
  clientlen = sizeof(clientaddr);
  while (1) {

    /*
     * recvfrom: receive a UDP datagram from a client
     */
    bzero(buf, BUFSIZE);
    n = recvfrom(sockfd, buf, BUFSIZE, 0,
		 (struct sockaddr *) &clientaddr, &clientlen);
    if (n < 0)
      error("ERROR in recvfrom");

    /* 
     * gethostbyaddr: determine who sent the datagram
     */
    hostp = gethostbyaddr((const char *)&clientaddr.sin_addr.s_addr, 
			  sizeof(clientaddr.sin_addr.s_addr), AF_INET);
    if (hostp == NULL)
      error("ERROR on gethostbyaddr");
    hostaddrp = inet_ntoa(clientaddr.sin_addr);
    if (hostaddrp == NULL)
      error("ERROR on inet_ntoa\n");
    printf("server received datagram from %s (%s)\n", 
	   hostp->h_name, hostaddrp);
    printf("server received %d/%d bytes: %s\n", strlen(buf), n, buf);

    if(strcmp(buf, "ls")==0){ //client input ls
      //printf("enter ls \n");
    DIR *d;
    struct dirent *dir;
    char path[1000]=".";
    d = opendir(path);
    char filename[1000];
    bzero(filename, 1000);
    //loop through directory
    if (d)
    {
        while ((dir = readdir(d)) != NULL)
        {
            //Condition to check regular file.
            if(dir->d_type==DT_REG){
             // for (int k = 0; k < strlen(filename); k++){
               // filename[k]='\0';
              //}
                strcat(filename,dir->d_name);
                strcat(filename,"  ");
                
               
        } 
         
            }  


        n = sendto(sockfd, filename, BUFSIZE, 0, 
	              (struct sockaddr *) &clientaddr, clientlen); //send ls 
        if (n < 0) 
          error("ERROR in sendto");   
        closedir(d);
        for (int k = 0; k < strlen(filename); k++){ //reset string
               filename[k]='\0';
              }
    }
    }
    else if(strcmp(buf, "exit")==0){ // user input exit
      //printf("enter exit \n");
      char bye[1000] = "goodbye";
      n = sendto(sockfd, bye, BUFSIZE, 0, 
	       (struct sockaddr *) &clientaddr, clientlen); //send goodbye message
    if (n < 0) 
      error("ERROR in sendto");
    }
    
    else{
      //printf("enter else \n");
      /* 
     * sendto: echo the input back to the client 
     */
    char  f1[BUFSIZE];
    char f2[BUFSIZE];
    char readContent[BUFSIZE];
    int count=0;
    FILE *fp;
    //parsing
    char * token = strtok(buf, " ");
    //printf("token %s\n", token);
    strcpy(f1,token);
    token = strtok(NULL, " ");
    if(token != NULL){ // if second word exists (filename)
      //printf("token2 %s\n", token);
    //f2 = token;
    //strcpy(f2,token);

    if(strcmp(f1, "delete")==0){
      strcpy(f2,token);
      if (remove(f2) == 0) { //if delete succesfully
        printf("The file is deleted successfully.\n");
        char deleteComplete[1000] = "delete complete";
      n = sendto(sockfd, deleteComplete, BUFSIZE, 0, 
	       (struct sockaddr *) &clientaddr, clientlen);
      if (n < 0) 
        error("ERROR in sendto");
      } 
      else { //if delete failed
        printf("The file is not deleted.\n");
        char deleteComplete[1000] = "Invalid delete";
      n = sendto(sockfd, deleteComplete, BUFSIZE, 0, 
	       (struct sockaddr *) &clientaddr, clientlen);
      if (n < 0) 
        error("ERROR in sendto");
      }
      
    }
    
    

    //printf("test1 %s\n", f1);

    //printf("test2 %s\n", f2);

    if(strcmp(f1, "get")==0){
    char  acknowledge[BUFSIZE];
    strcpy(f2,token); // second word (filename)
    fp = fopen (f2, "r+");
    if(fp != NULL){
      fseek(fp,0, SEEK_END);
    int sizeBufferNew = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    int last= sizeBufferNew % BUFSIZE; // remaining bytes
    while(fread(readContent, BUFSIZE, 1, fp)){
    
    

    n = sendto(sockfd, readContent, BUFSIZE, 0, 
	       (struct sockaddr *) &clientaddr, clientlen); //send file contents
    if (n < 0) 
      error("ERROR in sendto");
      
    n = recvfrom(sockfd, acknowledge, BUFSIZE, 0,
		 (struct sockaddr *) &clientaddr, &clientlen); // recieve acknowledge
    
    
    
    
    bzero(readContent,BUFSIZE);

    }
    fread(readContent, last, 1, fp); // last packet
    //printf("%s", readContent);
    sendto(sockfd, readContent, last, 0, 
	       (struct sockaddr *) &clientaddr, clientlen); // last packet
    bzero(readContent,BUFSIZE);
    n = recvfrom(sockfd, acknowledge, BUFSIZE, 0,
		 (struct sockaddr *) &clientaddr, &clientlen); // recieve acknowledge

    char finish[BUFSIZE];
    strcpy(finish,"get complete");
    n = sendto(sockfd, finish, BUFSIZE, 0, 
	     (struct sockaddr *) &clientaddr, clientlen); // stop recieving while loop
      
    }
    else{
    char finish[BUFSIZE];
    strcpy(finish,"get complete");
    n = sendto(sockfd, finish, BUFSIZE, 0, 
	     (struct sockaddr *) &clientaddr, clientlen); // stop recieving while loop if file doesnt exist

    }
    
    
    
    }
    if(strcmp(f1, "put")==0){ // put user input
      char  acknowledge[BUFSIZE];
      strcpy(f2,token);
      fp=fopen(f2,"w+");
      strcpy(acknowledge, "yo");
      while(strcmp(buf,"put complete")){
      
      
      
      n = recvfrom(sockfd, buf, BUFSIZE, 0,
		 (struct sockaddr *) &clientaddr, &clientlen);
    if (n < 0)
      error("ERROR in recvfrom");

    
      if (n < 0) 
        error("ERROR in sendto");
      
      if(strcmp(buf,"put complete")){
        
         
         fwrite(buf,n,1,fp);
          n = sendto(sockfd, acknowledge, BUFSIZE, 0, 
              (struct sockaddr *) &clientaddr, clientlen); //send acknowledgement
      }
      
      
      fflush(fp);
    
    }
    //char finish[BUFSIZE];
    //strcpy(finish,"put complete");
    //n = sendto(sockfd, finish, BUFSIZE, 0, 
	  //   (struct sockaddr *) &clientaddr, &clientlen);
    ///////bzero(buf,BUFSIZE);

    }

    //free(f1);
    //free(f2);
    //n = sendto(sockfd, buf, BUFSIZE, 0, 
	  //   (struct sockaddr *) &clientaddr, clientlen);
    //if (n < 0) 
    //  error("ERROR in sendto");
        
      }
    
  }
  //printf("fff");

    }
    
    
}
