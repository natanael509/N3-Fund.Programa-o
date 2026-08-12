#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#define bool int
#define true 1
#define false 0

struct contact{
	char name[51];
	char phone[16];
	char email[251];
};


typedef struct contact contact;

#define LIMIT 250
#define FILE_NAME "contacts.ccf"

contact contacts[LIMIT];
int counter = 0;


void cleanBuffer(){
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

void contactLoad(){
	FILE *file = fopen(FILE_NAME,"r");
	counter = 0;
	
	if(file != NULL){
		rewind(file);			
		
		while(!feof(file) && counter < LIMIT){
			if(fgets(contacts[counter].name, 50, file) != NULL){
				if(strlen(contacts[counter].name) > 1){
					fgets(contacts[counter].phone, 15, file);
					fgets(contacts[counter].email, 250, file);
					counter++;
				}
			}
		}
		fclose(file);
	}else{
		printf("Erro ao carregar contatos.\n");
	}
}

void contactSave(contact ctt, FILE *file){
	fputs(ctt.name, file);
	fputs(ctt.phone, file);
	fputs(ctt.email, file);
}

bool fileRewrite(int ignore){
	bool r = false;
	contact temp[LIMIT];
	int n = 0;
	int i;
	FILE *file;
	
	remove(FILE_NAME);
	file = fopen(FILE_NAME, "w+");
	
	if(file != NULL){
		for(i=0; i<counter; i++){
			if(i != ignore){
				contactSave(contacts[i], file);
				temp[n] = contacts[i];
				n++;
			}
		}
		
		for(i=0; i<n; i++){
			contacts[i] = temp[i];
		}
		counter = n;
		r = true;
		fclose(file);	
	}
	
	return r;
}

bool contactInsert(contact ctt){
	bool r = false;
	FILE *file = fopen(FILE_NAME, "a+");
	
	if(file != NULL){
		r = true;
		contactSave(ctt, file);
		contacts[counter] = ctt;
		counter++;
		fclose(file);
	}
	
	return r;
}

void contactCreate(){
	if(counter < LIMIT){
		contact ctt;
		
		printf("\nNOVO CONTATO\n");
		
		printf("Nome: ");
		fgets(ctt.name, 50, stdin);
		
		printf("Telefone: ");
		fgets(ctt.phone, 15, stdin);
		
		printf("E-mail: ");
		fgets(ctt.email, 250, stdin);
		
		if(contactInsert(ctt)){
			printf("\nContato salvo!\n");
		}else{
			printf("\nErro ao salvar contato.\n");
		}
	}else{
		printf("\nMemoria cheia.\n");
	}	
}

bool confirm(char *message){
	char r;
	
	printf("%s | S para SIM, outro para NAO: ", message);
	scanf(" %c", &r);
	cleanBuffer();
	
	if(r == 's' || r == 'S'){
		return true;
	}else{
		return false;
	}	
}

void contactDelete(int i){
	if(confirm("\nDeseja excluir este contato?")){
		if(fileRewrite(i)){			
			printf("\nContato excluido.\n\n");
		}		
	}
}

void menuSelect(){
	int selected = -1;
	int op = 0;
	
	printf("Informe o codigo do contato para selecionar | 0 para voltar ao menu : ");
	scanf("%i", &selected);
	cleanBuffer();
	
	if(selected > 0){
		if(selected <= counter){
			selected--;
			printf("\nSelecionado: %s\n", contacts[selected].name);
			printf("1 - Excluir\n");
			printf("Outro para sair\n");
			
			scanf("%i", &op);
			cleanBuffer();
			
			switch(op){
				case 1: contactDelete(selected);
				break;
			}	
		}else{
			printf("\nContato inexistente.\n\n");
		}
	}
}

void contactShow(int i){
	printf("[%i]\n", i+1);
	printf("%s", contacts[i].name);
	printf("%s", contacts[i].phone);
	printf("%s", contacts[i].email);
}

void contactList(){
	int i;
	printf("\nLISTA DE CONTATOS\n\n");
	
	for(i=0; i<counter; i++){
		contactShow(i);
		printf("------------------------\n");
	}
	
	if(counter > 0)
		menuSelect();
}

bool searchMatch(char *a, char *b, int i, int limit){
	if(a[i] == b[i]){
		i++;
		if(i<limit){
			return searchMatch(a, b, i, limit);
		}else{
			return true;
		}
	}else{
		return false;
	}
}

void contactSearch(){
	char name[51] = "";
	bool found = false;
	int limit;
	int i;
	
	printf("BUSCA CONTATO\n\n");
	printf("Digite o nome para busca: ");
	fgets(name, 50, stdin);
	
	limit = strlen(name);
	if (limit > 0) limit--;
	
	printf("\nRESULTADO\n\n");
	
	for(i=0; i<counter; i++){
		if((int)strlen(contacts[i].name) >= limit){
			if(searchMatch(name, contacts[i].name, 0, limit)){
				contactShow(i);	
				printf("----------------------------\n");
				found = true;
			}
		}
	}
	
	if(found){
		menuSelect();
	}
}

void menuDefault(){
	int op = 0;
	
	while(op != 5){
		printf("Selecione a opcao desejada:\n");
		printf("1 - Incluir contato\n");
		printf("2 - Listar contatos\n");
		printf("3 - Consultar contato pelo nome\n");
		printf("4 - Excluir contato\n");
		printf("5 - Sair\n");
		
		scanf("%i", &op);
		cleanBuffer();
		
		if(op != 5){
			switch(op){
				case 1: contactCreate();
				break;
				case 2: contactList();
				break;
				case 3: contactSearch();
				break;
				case 4: 
				
					menuSelect(); 
				break;
				default: printf("Opcao invalida.\n");
			}
		}else{
			printf("Goodbye!\n");
		}
	}
}

int main(){
	contactLoad();
	menuDefault();
	return 0;
}