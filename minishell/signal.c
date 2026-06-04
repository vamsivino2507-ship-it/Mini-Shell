#include"main.h"
#include<stdio.h>
//#include<signal.h
 



void signal_handler(int sig_num)
{
    

  
   

   if(sig_num==SIGINT)
   {

        if(pid > 0) // Checks if child process exists
        {
            kill(pid, SIGINT); // Sends SIGINT to child process
        }

        printf("\n");
       fflush(stdout);

      
     
      
        
       
      
   }
   if(sig_num==SIGTSTP)
   {
      
       if(pid>0)
       {
         kill(pid,SIGTSTP);


        int found=0;
          for(int i = 0; i < job_count; i++) // Loops through jobs
            {
                if(jobs[i].pid == pid) // Checks matching pid
                {
                    found = 1; // Sets found flag
                    break; // Exits loop
                }
            }


      

       

       if(found==0)
       {
          

            jobs[job_count].job_id = job_count + 1; // Assigns job id
                jobs[job_count].pid = pid; // Stores process id
                strcpy(jobs[job_count].cmd, current_cmd); // Copies command
                jobs[job_count].stopped = 1; // Marks job as stopped
                printf("\n[%d]+ Stopped %s\n",job_count + 1,current_cmd); // Displays stopped job

                job_count++; // Increments job count
                pid=0; // Resets pid

       }


      }

     

        printf("\n");
        fflush(stdout);
   }

}