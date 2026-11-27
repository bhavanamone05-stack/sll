#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct student
{
	int rollno;
	char name[50];
	float percentage;
	struct student *next;
}sll;

void add_record(sll **);
void display_records(sll *);
void delete_record(sll **);
void modify_record(sll **);
void save_records(sll *);
void read_records(sll **);
void deallocate(sll **);
void deleteall(sll **);
void reverse_links(sll **);
int count_node(sll *);
void sort_records(sll *);
int main()
{
	sll *headptr=0;
	char op;
	read_records(&headptr);
	while(1)
	{
		printf("a)add_new_record\n d)delete_record\n s)show_the_list\n m)modify_records\n v)save_records\n t)sort_list\n l)delete_all\n r)reverse_list\n e)exit\n");
		printf("Enter ur choice:\n");
		scanf(" %c",&op);
		switch (op)
		{
			case 'a':add_record(&headptr);break;
			case 'd':delete_record(&headptr);break;
			case 's':display_records(headptr);break;
			case 'm':modify_record(&headptr);break;
			case 'v':save_records(headptr);break;
			case 't':sort_records(headptr);break;
			case 'l':deleteall(&headptr);break;
			case 'r':reverse_links(&headptr);break;
			case 'e':printf("s)Save and exit\n e)Exit without saving\n");
				 char choose;
				 scanf(" %c",&choose);
				 switch(choose)
				 {
					 case 's':save_records(headptr);
						  deallocate(&headptr);exit(0);
					 case 'e':deallocate(&headptr);exit(0);
					 default:printf("unknown option\n");
				 }
			default:printf("unknown option\n");
		}
	}
	return 0;
}

void sort_records(sll *ptr)
{
	char op;
	int i,j,c=count_node(ptr);
	sll *p1=ptr,*p2;
	sll t;
	printf("n)sort with name\n p)sort with percentage\n");
	printf("Enter ur choice\n");
	scanf(" %c",&op);
	switch (op)
	{
		case 'n':
			for(i=0;i<c-1;i++)
			{
				p2=p1->next;
				for(j=0;j<c-1-i;j++)
				{
					if(strcmp(p1->name,p2->name)>0)
					{
						t.rollno=p1->rollno;
						p1->rollno=p2->rollno;
						p2->rollno=t.rollno;

						strcpy(t.name,p1->name);
						strcpy(p1->name,p2->name);
						strcpy(p2->name,t.name);

						t.percentage=p1->percentage;
						p1->percentage=p2->percentage;
						p2->percentage=t.percentage;
					}
					p2=p2->next;
				}
				p1=p1->next;
			}
			break;
		case 'p':for(i=0;i<c-1;i++)
			 {
				 p2=p1->next;
				 for(j=0;j<c-1-i;j++)
				 {
					 if(p1->percentage  <  p2->percentage)
					 {
						 t.rollno=p1->rollno;
						 p1->rollno=p2->rollno;
						 p2->rollno=t.rollno;

						 strcpy(t.name,p1->name);
						 strcpy(p1->name,p2->name);
						 strcpy(p2->name,t.name);

						 t.percentage=p1->percentage;
						 p1->percentage=p2->percentage;
						 p2->percentage=t.percentage;
					 }
					 p2=p2->next;
				 }
				 p1=p1->next;
			 }
			 break;
		default:printf("Unknown option\n");
	}

}

int count_node(sll *ptr)
{
	int c=0;
	while(ptr!=0)
	{
		c++;
		ptr=ptr->next;
	}
	return c;
}

void reverse_links(sll **ptr)
{
	int i,c=count_node(*ptr);
	if(c>1)
	{
		sll **a=malloc(sizeof(sll*)*c);
		sll *t=*ptr;
		for(i=0;i<c;i++)
		{
			a[i]=t;
			t=t->next;
		}
		for(i=c-1;i>0;i--)
			a[i]->next=a[i-1];
		a[0]->next=0;
		*ptr=a[c-1];
	}

}

void deleteall(sll **ptr)
{
	sll *del=*ptr;
	while(del)
	{
		*ptr=del->next;
		free(del);
		del=*ptr;
	}
}

void deallocate(sll **ptr)
{
	sll *temp=*ptr;
	while(temp)
	{
		*ptr=temp->next;
		free(temp);
		temp=*ptr;
	}

}


void read_records(sll **ptr)
{
	sll *new;
	FILE *fp=fopen("student.dat","r");
	if(fp==0)
	{
		printf("File not present\n");
		return;
	}
	while(1)
	{
		new=malloc(sizeof(sll));
		if(fscanf(fp,"%d%s%f",&new->rollno,new->name,&new->percentage)==-1)
			break;
		new->next=0;
		if(*ptr==0)
			*ptr=new;
		else
		{
			sll *last=*ptr;
			while(last->next)
				last=last->next;
			last->next=new;
		}
	}
	fclose(fp);
}


void save_records(sll *ptr)
{
	FILE *fp=fopen("student.dat","w");
	while(ptr)
	{
		fprintf(fp,"%d %s %f\n",ptr->rollno,ptr->name,ptr->percentage);
		ptr=ptr->next;
	}
	fclose(fp);
}


void modify_record(sll **ptr)
{
	if(ptr==0)
	{
		printf("No records available\n");
		return;
	}
	int rn,c=0,tar_rn;
	sll *temp=*ptr;
	char n[30],op;
	float per;
	printf("r)search by rollno\n n)search by name\n p)search by percentage\n");
	printf("Enter your choice\n");
	scanf(" %c",&op);
	switch (op){
		case 'n':
			printf("Enter name to search:\n");
			scanf("%s",n);
			while(temp)
			{
				if(strcmp(temp->name,n)==0)
				{
					printf("%d %s\n",temp->rollno,temp->name);
					tar_rn=temp->rollno;
					c++;
				}
				temp=temp->next;
			}
			if(c==0)
			{
				printf("No records found\n");
				return;
			}
			else if(c>1)
			{
				printf("Multiple records found choose your rollno\n");
				scanf("%d",&tar_rn);
			}
			rn=tar_rn;break;
		case 'p':
			printf("Enter percentage to search:\n");
			scanf("%f",&per);
			while(temp)
			{
				if(temp->percentage==per)
				{
					printf("%d %f\n",temp->rollno,temp->percentage);
					tar_rn=temp->rollno;
					c++;
				}
				temp=temp->next;
			}
			if(c==0)
			{
				printf("No record match\n");
				break;
			}
			else if(c>1)
			{
				printf("Multiple records found choose the rollno to modify\n");
				scanf("%d",&tar_rn);
			}
			rn=tar_rn;
			break;
		case 'r':printf("Enter rollno to modify:\n");
			 scanf("%d",&rn);
			 break;
		default:printf("Unknown option\n");
	}
	while(temp)
	{
		if(rn==temp->rollno)
		{
			printf("enter new name and percentage\n");
			scanf("%s%f",temp->name,&temp->percentage);
			printf("Record is modified\n");
		}
		temp=temp->next;
	}
	printf("Record not found\n");
}

void delete_record(sll **ptr)
{
	if(*ptr==0)
	{
		printf("************************\n");		
		printf("No records found\n");
		printf("************************\n");		
		return ;
	}
	int rn,c=0,tar;
	char Name[20],op;
	sll *del=*ptr,*prev,*temp=*ptr;
	printf("************************\n");		
	printf("r)delete by rollno n)delete by name\n");
	printf("************************\n");		
	printf("Enter your choice:\n");
	scanf(" %c",&op);
	switch(op)
	{
		case 'n':printf("Enter name to be deleted:\n");
			 scanf("%s",Name);
			 while(temp)
			 {
				 if(strcmp(temp->name,Name)==0)
				 {
					 printf("%d %s\n",temp->rollno,temp->name);
					 tar=temp->rollno;
					 c++;
				 }
				 temp=temp->next;
			 }
			 if(c==0)
			 {
				 printf("No record found\n");
				 return;
			 }
			 else if(c>1)
			 {
				 printf("multiple names found choose the rollno to delete\n");
				 scanf("%d",&tar);
			 }
			 rn=tar;
		case 'r':if(op=='r')
			 {
				 printf("Enter rollno to be deleted\n");
				 scanf("%d",&rn);
			 }
			 while(del)
			 {
				 if(rn==(del->rollno))
				 {
					 if(del==*ptr)
						 *ptr=del->next;
					 else
						 prev->next=del->next;
					 free(del);
					 return;
				 }
				 prev=del;
				 del=del->next;
			 }
			 printf("Record not found\n");
			 break;
		default:printf("unknown option\n");
	}
}



void add_record(sll **ptr)
{
	sll *new=malloc(sizeof(sll));
	new->next=0;
	sll *temp=*ptr;
	int roll=1;
	while(temp!=0)
	{
		if((temp->rollno) == roll)
		{
			roll++;
			temp=*ptr;
		}
		else
		{
			temp=temp->next;
		}
	}
	new->rollno=roll;
	printf("rollno is %d\n",new->rollno);
	printf("Enter name:\n");
	scanf("%s",new->name);
do{
	printf("Enter percentage:\n");
	scanf("%f",&new->percentage);
		if((new->percentage)<0.00 || (new->percentage)>100.00)
		{
			printf("Invalid percentage enter correct percentage\n");
		}
	}
	while((new->percentage)<0.0 || (new->percentage)>100.00);
	if(*ptr==0 || new->rollno < (*ptr)->rollno)
	{
		new->next=*ptr;
		*ptr=new;
	}
	else{
		sll *t=*ptr;
		while(t->next!=0 && new->rollno > t->next->rollno)
			t=t->next;
		new->next=t->next;
		t->next=new;
	}
	printf("Record added\n");
}

void display_records(sll *ptr)
{
	if(ptr==0)
	{
		printf("No student records available\n");
		return;
	}
	printf("-------------------------------------\n");
	printf("rollno Name Percentage\n");
	printf("-------------------------------------\n");
	while(ptr)
	{
		printf("%d %s %f\n",ptr->rollno,ptr->name,ptr->percentage);
		ptr=ptr->next;
	}
	printf("-------------------------------------\n");
}
