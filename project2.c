#include<stdio.h>
#include<string.h>
struct team{
   char name[20];
   int solved;
   int time;
};
struct team con[100];
int team_count=0;
char current_team[20];
void admin_register(){
    char new_username[20];
    char new_pass[20];
    printf("Enter new username:");
    scanf("%s",new_username);
    getchar();
    printf("Enter new Password:");
    scanf("%s",new_pass);
    getchar();
    FILE *file=fopen("admin.txt","w");
    if(file==NULL){
        printf("No data found!\n");
        return;
    }
    fprintf(file,"%s %s",new_username,new_pass);
    fclose(file);
    printf("Registration Successfull\nPlease login\n");
}

void team_register(){
    char new_username[20];
    char new_pass[20];
    printf("Enter new username:");
    scanf("%s",new_username);
    getchar();
    printf("Enter new password:");
    scanf("%s",new_pass);
    getchar();
    FILE *file=fopen("team.txt","a");
    if(file==NULL){
        printf("No data found!");
    }
    fprintf(file,"%s %s\n",new_username,new_pass);
    fclose(file);
    printf("Registration Successfull\nPlease login\n");
}

int team_login(){
   
char username[20];
char pass[20];
char stored_username[20];
char stored_pass[20];
printf("Enter username:");
scanf("%s",username);
getchar();
printf("Enter password:");
scanf("%s",pass);
getchar();
FILE *file=fopen("team.txt","r");
if(file==NULL){
    printf("No data found!");
}
while(fscanf(file,"%s %s",stored_username,stored_pass)!=EOF){
int u=strcmp(username,stored_username);
int p=strcmp(pass,stored_pass);
if(u==0 && p==0){
    strcpy(current_team,username);
    printf("Login Successfull\n");
    return 1;
   
}
}
fclose(file);
printf("Login failed!");
return 0;
}

int admin_login(){
char username[20];
char pass[20];
char stored_username[20];
char stored_pass[20];
printf("Enter username:");
scanf("%s",username);
getchar();
printf("Enter password:");
scanf("%s",pass);
getchar();
FILE *file=fopen("admin.txt","r");
if(file==NULL){
    printf("No data found!\n");
    return 0;
}
fscanf(file,"%s %s",stored_username,stored_pass);
fclose(file);
int r=strcmp(username,stored_username);
int s=strcmp(pass,stored_pass);
if(r==0 && s==0){
    printf("Login Successfull\n");
    return 1;
}
else{ printf("Login Failed\n");
    return 0;
}
}
void add_team(){
   
     if(team_count>=100){
        printf("The contest is full\n");
        return ;
    }
    printf("Enter team name:");
getchar();
    fgets(con[team_count].name,sizeof(con[team_count].name),stdin);
    con[team_count].name[ strcspn(con[team_count].name, "\n")]='\0';

        printf("Enter solved problems:");
scanf("%d",&con[team_count].solved);

printf("Enter solved time:");
scanf("%d",&con[team_count].time);

FILE *file=fopen("scorebord.txt","a");
if(file==NULL){
    printf("Error! couldn't open file\n");
    return;
}
    fprintf(file,"%s\n",con[team_count].name);
     fprintf(file,"%d\n",con[team_count].solved);
      fprintf(file,"%d\n",con[team_count].time);
     fclose(file);

    team_count++;
    printf("Team added successfully\n");
   
    
}


void submit_problem(){
    char search_name[20];
    int new_problems;
    int new_time;
    int found = 0;
   
    printf("Enter team name:");
getchar();
    fgets(search_name,sizeof(search_name),stdin);
    search_name[ strcspn(search_name, "\n")]='\0';

for(int i=0;i<team_count;i++){
if(strcmp(con[i].name, search_name)==0){
printf("Team found!\n");
printf("Enter total solved:");
scanf("%d",&new_problems);
printf("New solving time: ");
scanf("%d",&new_time);
con[i].solved+=new_problems;
con[i].time += new_time;
printf("Team %s solved %d problems",con[i].name,con[i].solved);
found++;
break;
}
}
if(found==0){
    printf("Invalid team name!\n");
    return;
}
FILE *file=fopen("scorebord.txt","w");
if(file==NULL){
    printf("Error! couldn't open file\n");
    return;
}
   for(int i=0;i<team_count;i++){
    fprintf(file,"%s\n",con[i].name);
    
     fprintf(file,"%d\n",con[i].solved);
      fprintf(file,"%d\n",con[i].time);
   }
     fclose(file);
}
void search_team(){
    char search_name[20];
    int found=0;
    printf("Enter name:");
    getchar();
    fgets(search_name,sizeof(search_name),stdin);
    search_name[strcspn(search_name,"\n")]='\0';
    for(int i=0;i<team_count;i++){
        if(strcmp(search_name,con[i].name)==0){
    printf("Team name:%s\n",con[i].name);
     printf("Problem solved:%d\n",con[i].solved);
     printf("Solving time:%d\n",con[i].time);
     found=1;
     break;    
    }
    }
    if(found==0){
    printf("Invalid team name!\n");
}
FILE*file=fopen("scorebord.txt","r");
if(file==NULL){
    printf("Error! couldn't open file\n");
    return;
}
for(int i=0;i<team_count;i++){
fscanf(file,"%s",con[i].name);
    
     fscanf(file,"%d",&con[i].solved);
      fscanf(file,"%d",&con[i].time);
}
fclose(file);
}

void delete_team(){
    char team[20];
    int found=0;
    printf("Enter team name:");
    getchar();
    fgets(team,20,stdin);
    team[strcspn(team,"\n")]='\0';
    for(int i=0;i<team_count;i++){
if(strcmp(team,con[i].name)==0){
    printf("Team name:%s\n",con[i].name);
     printf("Problem solved:%d\n",con[i].solved);
     printf("Solving time:%d\n",con[i].time);
     found=1;
     for(int j=i;j<team_count-1;j++){
        con[j]=con[j+1];
     }
     team_count--;
     break;    
    }
    }
    printf("Delete Successfull\n");
    if(found == 0){
        printf("Invalid team name!\n");
        return; 
    }
    FILE *file = fopen("scorebord.txt", "w");
    if(file == NULL){
        printf("Error! couldn't open file to save updates.\n");
        return;
    }
    
    for(int i = 0; i < team_count; i++){
        fprintf(file, "%s\n", con[i].name);
        fprintf(file, "%d %d\n", con[i].solved, con[i].time);
    }
    fclose(file);
}


void scoreboard(){
    for(int i=0;i<team_count-1;i++){
        for(int j=0;j<team_count-i-1;j++){
            if((con[j].solved < con[j+1].solved)|| (con[j].solved==con[j+1].solved && con[j].time>con[j+1].time)){
                struct team temporary=con[j];
                con[j]=con[j+1];
                con[j+1]=temporary;
            }

        }

    }
    printf("                           ----------------------\n");
    printf("                                SCOREBOARD\n");
    printf("                           ----------------------\n");
    printf("%-5s | %-20s | %-10s | %-10s\n", "Rank", "Team Name", "Solved", "Time (m)");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < team_count; i++)
    {
     printf("%-5d | %-20s | %-10d | %-10d\n", 
               i + 1,             
               con[i].name,       
               con[i].solved,     
               con[i].time);
    }
    
}

void winner(){
    for(int i=0;i<team_count-1;i++){
        for(int j=0;j<team_count-i-1;j++){
            if((con[j].solved < con[j+1].solved)|| (con[j].solved==con[j+1].solved && con[j].time>con[j+1].time)){
                struct team temporary=con[j];
                con[j]=con[j+1];
                con[j+1]=temporary;
            }

        }

    }
    
       printf("The Contest Winner is %s\n",con[0].name);
       printf("Problem solved:%d\n",con[0].solved);
       printf("Solving time:%d\n",con[0].time);
    
}

void dashbord(){
    int found=0;
for(int i=0;i<team_count-1;i++){
  for(int j=0;j<team_count-i-1;j++){
    if(con[j].solved<con[j+1].solved || (con[j].solved==con[j+1].solved && con[j].time>con[j+1].time)){
        struct team temp=con[j];
        con[j]=con[j+1];
        con[j+1]=temp;
        
    }
  }
}
for(int i=0;i<team_count;i++){
if(strcmp(current_team,con[i].name)==0){
    printf("Rank:%d\n",i+1);
    printf("Team name:%s\n",con[i].name);
    printf("Problem solved:%d\n",con[i].solved);
    printf("Solving time:%d\n",con[i].time);
    found=1;
    break;
}
}
}

void load_data(){
    FILE *file=fopen("scorebord.txt","r");
    if(file==NULL){
        return;
    }
    while (fgets(con[team_count].name,20,file)){
    con[team_count].name[strcspn(con[team_count].name,"\n")]='\0';
    fscanf(file,"%d %d\n",&con[team_count].solved,&con[team_count].time);
    team_count++;
    }
    fclose(file);
    
}
int main(){
    load_data();
     printf("                     ----------------------\n");
    printf("                      Welcome to the contest\n");
    printf("                      ----------------------\n");
    int type;
    printf("Select user type(1 for admin,2 for team):");
    scanf("%d",&type);
    if(type==1){
        FILE *check=fopen("admin.txt","r");
        if(check==NULL){
        admin_register();
        }
        else fclose(check);
    
    if( admin_login() == 1){
    int choice;
   do
   {
    printf("1.Add team\n");
    printf("2.Submit problems\n");
    printf("3.Search team\n");
    printf("4.Delete_team\n");
    printf("5.Scoreboard\n");
    printf("6.Declare winner\n");
    printf("7.Exit\n");
    printf("Enter your choice:");
    scanf("%d",&choice);
   
    switch (choice)
    {
    case 1:add_team();
        break;
    case 2:submit_problem();
        break;
    case 3:search_team();
        break;  
    case 4:delete_team();
        break; 
    case 5:scoreboard();
        break;
    case 6:winner();
        break;
    }
   } 
while(choice!=7);
return 0;
} 

}
else if(type==2){
    int choice;
    printf("1.Registration\n");
    printf("2.Login\n");
    printf("Enter your choice(1/2):");
    scanf("%d",&choice);
    if(choice==1){
        team_register();
    }
    else if(choice==2){
        
        if(team_login()==1){
      dashbord();
    }
    }
    
}
return 0;
}