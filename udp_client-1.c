/* 
 * udpclient.c - A simple UDP client
 * usage: udpclient <host> <port>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h> 

#define BUFSIZE 1024

//https://stackoverflow.com/questions/35823864/detecting-ctrl-d-in-c
//https://stackoverflow.com/questions/4204666/how-to-list-files-in-a-directory-in-a-c-program

/* 
 * error - wrapper for perror
 */
void error(char *msg) {
    perror(msg);
    exit(0);
}

int main(int argc, char **argv) {
    int sockfd, portno, n;
    int serverlen;
    struct sockaddr_in serveraddr;
    struct hostent *server;
    char *hostname;
    char buf[BUFSIZE];

    /* check command line arguments */
    if (argc != 3) {
       fprintf(stderr,"usage: %s <hostname> <port>\n", argv[0]);
       exit(0);
    }
    hostname = argv[1];
    portno = atoi(argv[2]);

    /* socket: create the socket */
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) 
        error("ERROR opening socket");

    /* gethostbyname: get the server's DNS entry */
    server = gethostbyname(hostname);
    if (server == NULL) {
        fprintf(stderr,"ERROR, no such host as %s\n", hostname);
        exit(0);
    }

    /* build the server's Internet address */
    bzero((char *) &serveraddr, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, 
	  (char *)&serveraddr.sin_addr.s_addr, server->h_length);
    serveraddr.sin_port = htons(portno);


    

    while(1){
    /* get a message from the user */
    bzero(buf, BUFSIZE);
    printf("\nPlease enter msg: ");
    fgets(buf, BUFSIZE, stdin);
    if (feof(stdin)){          // CTRL + D
      printf("Goodbye \n");
      return 1;
    } 


    buf[strlen(buf)-1] = '\0';
    /* send the message to the server */
    serverlen = sizeof(serveraddr);
    n = sendto(sockfd, buf, strlen(buf), 0, &serveraddr, serverlen);
    if (n < 0) 
      error("ERROR in sendto");


   
    if(strcmp(buf, "ls")==0){
      n = recvfrom(sockfd, buf, BUFSIZE, 0, &serveraddr, &serverlen); //recieve files in directory
    if (n < 0) 
      error("ERROR in recvfrom");
    
    printf("Echo from server: %s\n", buf);
    
    }
    else if(strcmp(buf, "exit")==0){  
      n = recvfrom(sockfd, buf, BUFSIZE, 0, &serveraddr, &serverlen); // Recieve exit message from server
      if (n < 0) 
        error("ERROR in recvfrom");
      printf("Echo from server: %s\n", buf);
      return 1;
    
    }
    else{
      char  f1[BUFSIZE];
    char f2[BUFSIZE];
    char * token;
    
    token = strtok(buf, " ");
    strcpy(f1,token);
    //printf("%s",f1);
    //token = strtok(NULL, " ");
    //strcpy(f2,token);

    if(strcmp(f1, "delete")==0){
      token = strtok(NULL, " ");
      if(token == NULL){  // if there is no second input (filename)
        error("Invalid file");
      }
      strcpy(f2,token);
      n = recvfrom(sockfd, buf, BUFSIZE, 0, &serveraddr, &serverlen);
      if (n < 0) 
        error("ERROR in recvfrom");
      //printf("Echo from server: %s\n", buf);

    }
    

    else if(strcmp(f1, "get")==0){
      char acknowledge[BUFSIZE];
      token = strtok(NULL, " ");
      if(token == NULL){ // if there is no second input (filename)
        error("Invalid file");
      }

      strcpy(f2,token);
      //printf("%s\n",token);
      FILE * fp;
      fp=fopen(f2,"w+"); 
      strcpy(acknowledge, "yo"); // acknowledge string
      while(strcmp(buf,"get complete")){

      
      
      n = recvfrom(sockfd, buf, BUFSIZE, 0, &serveraddr, &serverlen); // recieve file content

      
    if (n < 0) 
      error("ERROR in sendto");
      
      if(strcmp(buf,"get complete")){
        fwrite(buf,n,1,fp);
        n = sendto(sockfd, acknowledge, BUFSIZE, 0,  
                (struct sockaddr *) &serveraddr, serverlen); // send acknowlegde message
      }
      
      
      fflush(fp);
    
      }

    }
    // if first word is put
    else if(strcmp(f1, "put")==0){
    char acknowledge[BUFSIZE];
    token = strtok(NULL, " ");
    if(token == NULL){
        error("Invalid file");
      }
    //printf("%s\n",token);
    strcpy(f2,token);
    char readContent[BUFSIZE];  
    FILE *fp;
    fp = fopen (f2, "r+");
    if(fp != NULL){
    fseek(fp,0, SEEK_END);
    int sizeBufferNew = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    int last= sizeBufferNew % BUFSIZE;
    while(fread(readContent, BUFSIZE, 1, fp)){

    
    n = sendto(sockfd, readContent, BUFSIZE, 0, 
	       (struct sockaddr *) &serveraddr, serverlen); // send file content
    if (n < 0) 
      error("ERROR in sendto");

    n = recvfrom(sockfd, acknowledge, BUFSIZE, 0, &serveraddr, &serverlen); // recieve acknowlegde message
    
    bzero(readContent,BUFSIZE);

    }
    fread(readContent, last, 1, fp);
    //printf("%s", readContent);
    sendto(sockfd, readContent, last, 0, 
	       (struct sockaddr *) &serveraddr, serverlen); // last packet (less than bufsize)
    bzero(readContent,BUFSIZE);
    //bzero(buf,BUFSIZE);
    n = recvfrom(sockfd, acknowledge, BUFSIZE, 0, &serveraddr, &serverlen); // recieve acknowlegde message
    char finish[BUFSIZE];
    strcpy(finish,"put complete");
    n = sendto(sockfd, finish, BUFSIZE, 0, 
	       (struct sockaddr *) &serveraddr, serverlen); // Send to stop put recieving packets loop
    if (n < 0) 
      error("ERROR in sendto");

    //recvfrom(sockfd, buf, BUFSIZE, 0, &serveraddr, &serverlen);
    }
    else{
      char finish[BUFSIZE];
    strcpy(finish,"put complete");
    n = sendto(sockfd, finish, BUFSIZE, 0, 
	       (struct sockaddr *) &serveraddr, serverlen); // when file doesnt exist
    if (n < 0) 
      error("ERROR in sendto");

    }

    }
    else{
      strcpy(buf,"Invalid option"); // Incorrect user inputs

    }
    
    /* print the server's reply */
    
    //n = recvfrom(sockfd, buf, BUFSIZE, 0, &serveraddr, &serverlen);
    //if (n < 0) 
    //  error("ERROR in recvfrom");
    
    printf("Echo from server: %s\n", buf); // send message to client

    }
    
}
return 0;
}
