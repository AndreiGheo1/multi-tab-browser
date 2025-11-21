/* GHEORGHITA Andrei - grupa 313 CA */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

struct page {
	int id;
	char url[50];
	char *description;
};

struct tab {
	int id;
	struct page *currentPage;
	struct stack *backwardStack;
	struct stack *forwardStack;
};

//nod in lista de taburi
struct tabNode {
	struct tab *tab;
	struct tabNode *next, *prev;
};

//lista de taburi in care retin adresa santinelei si nodul-tab curent
struct tabsList {
	struct tabNode *santinela;
	struct tabNode *current_tab;
	unsigned int data_size;
	unsigned int size;
};

struct browser {
	struct tab *current;
	struct tabsList *list; 
};

//structura de care ma folosesc in navigarea stivelor
//forward si backward dintr un tab
struct page_navigation {
	struct page* content;
	struct page_navigation* next;
};

//lista simplu inlantuita pentru stivele forward si backward
typedef struct linked_list_t linked_list_t;
struct linked_list_t
{
	struct page_navigation *head;
	unsigned int data_size;
	unsigned int size;
};

//structura pentru stiva
struct stack {
	linked_list_t *list;
};

//creeaza lista pentru stive
linked_list_t*
ll_create()
{
	linked_list_t *list = (linked_list_t*)malloc(sizeof(linked_list_t));
	if (!list) {
		return NULL;
	}

	list->head = NULL;
	list->data_size = sizeof(struct page);
	list->size = 0;

	return list;
}

//initializeaza ambele stive backward si forward
void
st_create(struct browser* browser)
{
	browser->current->backwardStack = (struct stack*)malloc(sizeof(struct stack));
	browser->current->forwardStack = (struct stack*)malloc(sizeof(struct stack));
	browser->current->backwardStack->list = ll_create();
	browser->current->forwardStack->list = ll_create();
}

//aloca memorie pentru lista de taburi
struct tabsList*
tl_create()
{
	struct tabsList *tl = (struct tabsList*)malloc(sizeof(struct tabsList));
	tl->current_tab = NULL;
	tl->santinela = NULL;
	tl->size = 0;
	tl->data_size = sizeof(struct tab);
	return tl;
}

//aloca memorie pentru browser
struct browser*
browser_create()
{
	struct browser* browser = (struct browser*)malloc(sizeof(struct browser));
	browser->current = NULL;
	browser->list = tl_create();
	return browser;
}

/* 
creeaza browser-ul initial care consta in alocarea de memorie pentru santinela
si pentru nodul urmator santinelei, adica nodul head care are id-ul 0 iar in tabul
la care pointeaza head am initializat stivele backward si forward si am atribuit
pagina cu id-ul, url-ul, si descrierea initiala din cerinta, iar nodul
santinela l-am facut doar sa pointeze catre un tab care contine doar id-ul -1
pentru a ma ajuta sa navighez mai usor in lista de taburi si am facut legaturile
intre nodul santinela si cel de dupa el, head-ul
*/
void
initial_browser(struct browser* browser)
{
	browser->list->santinela = (struct tabNode*)malloc(sizeof(struct tabNode));
	browser->list->santinela->tab = (struct tab*)malloc(sizeof(struct tab));
	struct tabNode* head = browser->list->santinela->next;
	head = (struct tabNode*)malloc(sizeof(struct tabNode));
	head->tab = (struct tab*)malloc(sizeof(struct tab));
	head->tab->currentPage = (struct page*)malloc(sizeof(struct page));
	head->tab->id = 0;
	strcpy(head->tab->currentPage->url, "https://acs.pub.ro/");
	char *tmp = "Computer Science\n";
	head->tab->currentPage->description = (char *)malloc(strlen(tmp) + 1);
	strcpy(head->tab->currentPage->description, tmp);

	head->tab->currentPage->id = 0;

	browser->list->santinela->tab->id = -1;

	browser->list->santinela->next = head;
	browser->list->santinela->prev = head;
	head->next = browser->list->santinela;
	head->prev = browser->list->santinela;

	browser->list->current_tab = head;
	browser->current = head->tab;
	st_create(browser);
	browser->current->id = 0;
	browser->list->current_tab->tab->id = 0;
	browser->list->size++;
}

/*
adauga un tab la lista de taburi si functia retine id-ul ultimului
tab adaugat pentru o gestionare a id-urilor mai usoara si am facut
legaturile intre noul nod si restul listei si am setat adresa
tabului nod curent ca fiind noul nod si adresa catre continut 
am atribuit-o la browser->current
*/
void add_tab(struct browser* browser, int *id_cnt) 
{
	if (!browser || !browser->list) {
		return;
	}

	struct tabNode* new_tab = (struct tabNode*)malloc(sizeof(struct tabNode));

	new_tab->tab = (struct tab*)malloc(sizeof(struct tab));

	new_tab->tab->id = *id_cnt;
	(*id_cnt)++;

	new_tab->tab->backwardStack = (struct stack*)malloc(sizeof(struct stack));
	new_tab->tab->backwardStack->list = ll_create();

	new_tab->tab->forwardStack = (struct stack*)malloc(sizeof(struct stack));
	new_tab->tab->forwardStack->list = ll_create();

	new_tab->tab->currentPage = (struct page*)malloc(sizeof(struct page)); 
	new_tab->tab->currentPage->id = 0;

	strcpy(new_tab->tab->currentPage->url, "https://acs.pub.ro/");

	char *tmp = "Computer Science\n";
	new_tab->tab->currentPage->description = (char *)malloc(strlen(tmp) + 1);
	strcpy(new_tab->tab->currentPage->description, tmp);
	
	new_tab->next = browser->list->santinela;
	new_tab->prev = browser->list->santinela->prev;
	browser->list->santinela->prev->next = new_tab;
	browser->list->santinela->prev = new_tab;

	browser->list->current_tab = new_tab;
	browser->current = browser->list->current_tab->tab;

	browser->list->size++;
}

/*
verifica daca exista tabul cu id-ul primit la comanda NEW_TAB
si returneaza 1 daca exista si 0 daca nu exista
*/
int existent_tab_check(struct browser* browser, int id)
{
	struct tabNode *curr = browser->list->santinela->next;
	for (unsigned int i = 0; i < browser->list->size; i++) {
		if (curr->tab->id == id) {
			return 1;
		}
			curr = curr->next;
	}
	return 0;
}

/*
returneaza nodul tab care se afla la adresa nodului tab curent
si reface legaturile, nodul tab curent devenind nodul precedent
nodului sters
*/
struct tabNode*
remove_tab(struct browser* browser)
{
	struct tabNode* removed_tab = browser->list->current_tab;
	removed_tab->prev->next = removed_tab->next;
	removed_tab->next->prev = removed_tab->prev;
	browser->list->current_tab = removed_tab->prev;
	browser->current = browser->list->current_tab->tab;
	browser->list->size--;
	return removed_tab;
}

/*
extrage ultima pagina adaugata in stiva backward si face o
copie pentru ea care este utila pentru alta functie si pentru
a putea elibera din stiva pagina stearsa
*/
struct page*
get_last_page_backwardStack(struct browser* browser, FILE* out)
{
	if (browser->current->backwardStack->list->head == NULL) {
		fprintf(out, "403 Forbidden\n");
	} else {
		struct page_navigation *removed = browser->current->backwardStack->list->head;
		browser->current->backwardStack->list->head = removed->next;
		browser->current->backwardStack->list->size--;

		struct page *copy = (struct page*)malloc(sizeof(struct page));
		copy->id = removed->content->id;
		strcpy(copy->url, removed->content->url);
		copy->description = (char *)malloc(strlen(removed->content->description) + 1);
		strcpy(copy->description, removed->content->description);

		free(removed->content->description);
		free(removed->content);
		free(removed);

		return copy;
	}
	return NULL;
}

/*
extrage ultima pagina adaugata in stiva forward si face o
copie pentru ea care este utila pentru alta functie si pentru
a putea elibera din stiva pagina stearsa
*/
struct page*
get_last_page_forwardStack(struct browser* browser, FILE *out)
{
	if (browser->current->forwardStack->list->head == NULL) {
		fprintf(out, "403 Forbidden\n");
	} else {
		struct page_navigation *removed = browser->current->forwardStack->list->head;
		browser->current->forwardStack->list->head = removed->next;
		browser->current->forwardStack->list->size--;

		struct page *copy = (struct page*)malloc(sizeof(struct page));
		copy->id = removed->content->id;
		strcpy(copy->url, removed->content->url);
		copy->description = (char *)malloc(strlen(removed->content->description) + 1);
		strcpy(copy->description, removed->content->description);

		free(removed->content->description);
		free(removed->content);
		free(removed);

		return copy;
	}
	return NULL;
}

/*
adauga o pagina intr-o stiva, indiferent daca e forward sau
backward si face legaturile in stiva respectiva, iar pagina
adaugata este mereu capul listei
*/
void
add_page(linked_list_t* list, struct page* new_data)
{
	struct page_navigation* new_page = (struct page_navigation*)malloc(sizeof(struct page_navigation));
	new_page->content = (struct page*)malloc(sizeof(struct page));
	new_page->content->id = new_data->id;
	strcpy(new_page->content->url, new_data->url);
	new_page->content->description = (char *)malloc(strlen(new_data->description) + 1);
	strcpy(new_page->content->description, new_data->description);

	new_page->next = list->head;
	list->head = new_page;

	list->size++;
}

//adauga pagina in stiva backward, dar daca stiva nu e declarata
//se iese din functie
void
st_push_backwardStack(struct browser* browser, struct page *new_data)
{
	if (!browser->current->backwardStack || !browser->current->backwardStack->list) {
		return;
	} else {
		add_page(browser->current->backwardStack->list, new_data);
	}
}

//adauga pagina in stiva forward, dar daca stiva nu e declarata
//se iese din functie
void
st_push_forwardStack(struct browser* browser, struct page *new_data)
{
	if (!browser->current->forwardStack || !browser->current->forwardStack->list) {
		return;
	} else {
		add_page(browser->current->forwardStack->list, new_data);
	}
}

//elibereaza memorie pentru stiva backward
void st_clear_backwardStack(struct browser *browser)
{
	if (!browser->current->backwardStack || !browser->current->backwardStack->list) {
		return;
	}
	
	while(browser->current->backwardStack->list->size > 0) {
		struct page_navigation *curr_page = browser->current->backwardStack->list->head;
		if (!curr_page) {
			break;
		}
		
		browser->current->backwardStack->list->head = curr_page->next;
		
		if (curr_page->content) {
			if (curr_page->content->description) {
				free(curr_page->content->description);
			}
			free(curr_page->content);
		}
		
		free(curr_page);
		browser->current->backwardStack->list->size--;
	}
}

//elibereaza memorie pentru stiva forward
void st_clear_forwardStack(struct browser *browser)
{
	if (!browser->current->forwardStack || !browser->current->forwardStack->list) {
		return;
	}
	
	while(browser->current->forwardStack->list->size > 0) {
		struct page_navigation *curr_page = browser->current->forwardStack->list->head;
		if (!curr_page) {
			break;
		}
		
		browser->current->forwardStack->list->head = curr_page->next;
		
		if (curr_page->content) {
			if (curr_page->content->description) {
				free(curr_page->content->description);
			}
			free(curr_page->content);
		}
		
		free(curr_page);
		browser->current->forwardStack->list->size--;
	}
}

/*
inchide nodul tab curent prin a elibera memoria ocupata de
stivele forward si backward din structura tab, dar si pagina
curenta care era deschisa la tabul pe care vreau sa-l inchid
apoi eliberez memoria pentru intreaga structura tab si pentru
nodul care face legaturile
*/
void
close(struct browser* browser) 
{
	struct tabNode* removed_tab_node = remove_tab(browser);
	free(removed_tab_node->tab->currentPage->description);
	free(removed_tab_node->tab->currentPage);
	if (removed_tab_node->tab->backwardStack) {
		struct page_navigation *curr1 = removed_tab_node->tab->backwardStack->list->head;
		while (curr1) {
			struct page_navigation *tmp1 = curr1;
			curr1 = curr1->next;
			free(tmp1->content->description);
			free(tmp1->content);
			free(tmp1);
		}
		removed_tab_node->tab->backwardStack->list->head = NULL;
		free(removed_tab_node->tab->backwardStack->list);
		free(removed_tab_node->tab->backwardStack);
	}
	if (removed_tab_node->tab->forwardStack) {
		struct page_navigation *curr2 = removed_tab_node->tab->forwardStack->list->head;
		while (curr2) {
			struct page_navigation *tmp2 = curr2;
			curr2 = curr2->next;
			free(tmp2->content->description);
			free(tmp2->content);
			free(tmp2);
		}
		removed_tab_node->tab->forwardStack->list->head = NULL;
		free(removed_tab_node->tab->forwardStack->list);
		free(removed_tab_node->tab->forwardStack);
	}
	free(removed_tab_node->tab);
	free(removed_tab_node);
}


//seteaza tabul curent la id-ul pe care il primeste functia
void open(struct browser* browser, int id)
{
	struct tabNode *curr = browser->list->santinela->next;
	for (unsigned int i = 0; i < browser->list->size; i++) {
		if (curr->tab->id == id) {
			browser->list->current_tab = curr;
			browser->current = curr->tab;
		}
		curr = curr->next;
	}
}

/*
muta nodul curent la nodul urmator lui, dar daca urmatorul
este nodul santinela, atunci trecem peste el
*/
void next(struct browser* browser)
{
	browser->list->current_tab = browser->list->current_tab->next;
	if (browser->list->current_tab->tab->id == -1) {
		browser->list->current_tab = browser->list->current_tab->next;
	}
	browser->current = browser->list->current_tab->tab;
}

/*
muta nodul curent la nodul precedent lui, dar daca urmatorul
este nodul santinela, atunci trecem peste el
*/
void prev(struct browser* browser)
{
	browser->list->current_tab = browser->list->current_tab->prev;
	if (browser->list->current_tab->tab->id == -1) {
		browser->list->current_tab = browser->list->current_tab->prev;
	}
	browser->current = browser->list->current_tab->tab;
}

/*
prin aceasta functie am adaugat in stiva backward pagina curenta
si am eliberat memoria pentru aceasta, iar apoi am facut o copie
pe care am atribuit-o la pagina curenta si am eliberat memoria
pentru stiva forward
*/
void page(struct browser* browser, struct page** pages, int pos)
{
	st_push_backwardStack(browser, browser->current->currentPage);
	free(browser->current->currentPage->description);
	free(browser->current->currentPage);
	struct page *copy = (struct page*)malloc(sizeof(struct page));
	copy->id = pages[pos]->id;
	strcpy(copy->url, pages[pos]->url);
	copy->description = (char *)malloc(strlen(pages[pos]->description) + 1);
	strcpy(copy->description, pages[pos]->description);
	browser->current->currentPage = copy;
	st_clear_forwardStack(browser);
}

/*
Se ia ultimul element adaugat la stiva backward si se adauga
pagina curenta la stiva forward. Apoi initializez o pagina care
copiaza continutul elementului extras din stiva backward si
eliberez memoria pentru pagina curenta pentru a putea sa o
redirectionam catre copia facuta care contine valorile vrute
in siguranta. La final eliberez memoria si pentru nodul extras
*/
void backward(struct browser* browser, FILE* out)
{
	struct page *last = get_last_page_backwardStack(browser, out);
	if (last == NULL) {
		return;
	}
	st_push_forwardStack(browser, browser->current->currentPage);

	struct page *copy = (struct page*)malloc(sizeof(struct page));
	copy->id = last->id;
	strcpy(copy->url, last->url);
	copy->description = (char *)malloc(strlen(last->description) + 1);
	strcpy(copy->description, last->description);

	free(browser->current->currentPage->description);
	free(browser->current->currentPage);

	browser->current->currentPage = copy;

	free(last->description);
	free(last);
}

/*
Se ia ultimul element adaugat la stiva forward si se adauga
pagina curenta la stiva backward. Apoi initializez o pagina care
copiaza continutul elementului extras din stiva forward si
eliberez memoria pentru pagina curenta pentru a putea sa o
redirectionam catre copia facuta care contine valorile vrute
in siguranta. La final eliberez memoria si pentru nodul extras
*/
void forward(struct browser* browser, FILE *out)
{
	struct page *last = get_last_page_forwardStack(browser, out);
	if (last == NULL) {
		return;
	}
	st_push_backwardStack(browser, browser->current->currentPage);

	struct page *copy = (struct page*)malloc(sizeof(struct page));
	copy->id = last->id;
	strcpy(copy->url, last->url);
	copy->description = (char *)malloc(strlen(last->description) + 1);
	strcpy(copy->description, last->description);

	free(browser->current->currentPage->description);
	free(browser->current->currentPage);

	browser->current->currentPage = copy;

	free(last->description);
	free(last);
}

/*
afisez id-urile taburilor care sunt in memorie si descrierea
paginii curente
*/
void print(struct browser *browser, FILE *out)
{
	struct tabNode *curr;
	curr = browser->list->santinela->next;
	while (curr != browser->list->santinela && curr->tab->id != browser->current->id) {
		curr = curr->next;
	}
	for (unsigned int i = 0; i < browser->list->size; i++)
	{
		if (curr->tab->id == -1) {
			curr = curr->next;
		}
		fprintf(out, "%d ", curr->tab->id);
		curr = curr->next;

	}
	fprintf(out, "\n");
	fprintf(out, "%s", browser->current->currentPage->description);
}

//alocare pentru stiva auxiliara
struct stack *
st_create_temp()
{
	struct stack *stack = (struct stack *)malloc(sizeof(struct stack));
	stack->list = ll_create();
	return stack;
}

//push pentru stiva auxiliara
void
st_push(struct stack *st, struct page *new_data)
{
	if(!st) {
		return;
	} else if (st->list) {
		add_page(st->list, new_data);
	}
}

/*
Este parcursa lista de taburi pana la tabul cu id-ul primit
la comanda PRINT_HISTORY si correct o sa pointeze la nodul
cu id-ul respectiv. Cream o stiva auxiliara in care introducem
elementele din stiva forward incepand cu ultimul element introdus
pentru a face afisarea elementelor din forward mai usoara. Afisam
url-urile din stiva temp, din pagina curenta si din stiva backward.
La final eliberam din stiva auxiliara paginilie atribuite, lista si
intreaga structura. 
*/
void print_history(struct browser *browser, int id, FILE *out)
{
	struct tabNode *curr = browser->list->santinela->next;
	struct tabNode *correct;
	for (unsigned int i = 0; i < browser->list->size; i++) {
		if (curr->tab->id == id) {
			correct = curr;
		}
		curr = curr->next;
	}

	struct stack *temp = st_create_temp();
	struct page_navigation *curr1 = correct->tab->forwardStack->list->head;
	while (curr1) {
		st_push(temp, curr1->content);
		curr1 = curr1->next;
	}

	
	struct page_navigation *curr2 = temp->list->head;
	while (curr2) {
		fprintf(out, "%s\n", curr2->content->url);
		curr2 = curr2->next;
	}

	fprintf(out, "%s\n", correct->tab->currentPage->url);
	
	struct page_navigation *curr3 = correct->tab->backwardStack->list->head;
	while (curr3) {
		fprintf(out, "%s\n", curr3->content->url);
		curr3 = curr3->next;
	}
	struct page_navigation *tmp = temp->list->head;
	while (tmp) {
		struct page_navigation *curr4 = tmp;
		tmp = tmp->next;
		free(curr4->content->description);
		free(curr4->content);
		free(curr4);
	}
	free(temp->list);
	free(temp);
}

/*
Se elibereaza pentru fiecare nod tab continutul. Pentru fiecare
nod stivele forward si backward ce contin istoricul de pagini,
apoi se elibereaza pagina curenta. Din fiecare tab se elibereaza
descrierea pentru ca este alocata dinamic, iar apoi intreaga
structura tab si nodul care pointeaza catre structura. Nodurile
head si santinela sunt tratate separat pentru ca functia close
este folosita numai pentru restul nodurilor. La final se
elibereaza memoria pentru lista de taburi si browser-ul.
*/
void free_browser(struct browser* browser)
{
	if (!browser || !browser->list) {
		return;
	}
	struct tabNode *santinela = browser->list->santinela;
	struct tabNode *curr = browser->list->santinela->next;
	while (curr != santinela) {
		struct tabNode *next = curr->next;
		if (curr->tab->id != 0) {
			browser->list->current_tab = curr;
			browser->current = curr->tab;
			close(browser);
		} else {
			curr->prev->next = curr->next;
			curr->next->prev = curr->prev;

			free(curr->tab->currentPage->description);
			free(curr->tab->currentPage);
			
			if (curr->tab->backwardStack) {
				struct page_navigation *curr1 = curr->tab->backwardStack->list->head;
				while (curr1) {
					struct page_navigation *tmp1 = curr1;
					curr1 = curr1->next;
					free(tmp1->content->description);
					free(tmp1->content);
					free(tmp1);
				}
				free(curr->tab->backwardStack->list);
				free(curr->tab->backwardStack);
			}
			
			if (curr->tab->forwardStack) {
				struct page_navigation *curr2 = curr->tab->forwardStack->list->head;
				while (curr2) {
					struct page_navigation *tmp2 = curr2;
					curr2 = curr2->next;
					free(tmp2->content->description);
					free(tmp2->content);
					free(tmp2);
				}
				free(curr->tab->forwardStack->list);
				free(curr->tab->forwardStack);
			}
			
			free(curr->tab);
			free(curr);
			browser->list->size--;
		}
		curr = next;
	}
	if (santinela) {
		if (santinela->tab) {
			free(santinela->tab);
		}
		free(santinela);
	}
	free(browser->list);
	free(browser);
}

/*
functie in care se elibereaza toate paginile alocate
*/
void free_pages(struct page **pages, int nr_pages)
{
	for (int i = 0; i < nr_pages; i++) {
		if (pages[i]) {
			free(pages[i]->description);
			free(pages[i]);
		}
	}
	free(pages);
}

/*
In functia main am alocat memorie pentru toate paginile si am
apelat comenzile. Pentru fiecare linie citita de tema1.in care
continea un id sau un url am sters elementul newline de la final,
iar fiecare id l-am transformat de tip int, dar pentru cele ce
contineau descrierea am lasat newline-ul. Pentru fiecare functie
care nu putea fi apelata am scris in fisierul tema1.out mesajul:
"403 Forbidden\n", dar daca putea fi apelata m-am folosit de
functiile prezentate. La final am inchis fisierele si am eliberat
memoria ramasa.
*/
int main(void)
{
	char line[256];
	struct browser *browser = browser_create(); initial_browser(browser);
	struct page **pages = (struct page **)malloc(50 * sizeof(struct page*));
	FILE *in = fopen("tema1.in", "rt"); FILE *out = fopen("tema1.out", "wt");
	fgets(line, sizeof(line), in); line[strcspn(line, "\n")] = '\0';
	int nr_pages = atoi(line), i = 0;
	for (int i = 0; i < nr_pages; i++) {
		pages[i] = (struct page*)malloc(sizeof(struct page));
	}
	while(i < nr_pages) {
		fgets(line, sizeof(line), in); line[strcspn(line, "\n")] = '\0';
		pages[i]->id = atoi(line);
		fgets(line, sizeof(line), in); line[strcspn(line, "\n")] = '\0';
		strcpy(pages[i]->url, line);
		fgets(line, sizeof(line), in);
		pages[i]->description = (char *)malloc(strlen(line) + 1);
		strcpy(pages[i]->description, line);
		i++;
	}
	fgets(line, sizeof(line), in); line[strcspn(line, "\n")] = '\0';
	int nr_commands = atoi(line), cnt = 0, id_cnt = 1;
	while (cnt < nr_commands) {
		fgets(line, sizeof(line), in); line[strcspn(line, "\n")] = '\0';
		char *command = strtok(line, " ");
		if (strcmp(command, "NEW_TAB") == 0) {
			add_tab(browser, &id_cnt);
		} else if (strcmp(command, "CLOSE") == 0) {
			if (browser->list->size == 1 || browser->list->current_tab->tab->id == 0) {
				fprintf(out, "403 Forbidden\n");
			} else {
			close(browser);
			}
		} else if (strcmp(command, "OPEN") == 0) {
			char *number = strtok(NULL, " "); int new_id = atoi(number);
			if (existent_tab_check(browser, new_id) == 0) {
				fprintf(out, "403 Forbidden\n");
			} else {
				open(browser, new_id);
			}
		} else if (strcmp(command, "NEXT") == 0) {
			next(browser);
		} else if (strcmp(command, "PREV") == 0) {
			prev(browser);
		} else if (strcmp(command, "PRINT") == 0) {
			print(browser, out);
		} else if (strcmp(command, "PAGE") == 0) {
			char *number = strtok(NULL, " "); 
			int new_id = atoi(number);
			int ok = 0, pos;
			for (int i = 0; i < nr_pages; i++) {
				if (new_id == pages[i]->id) {
					ok = 1; pos = i;
				}
			}
			if (ok == 0) {
				fprintf(out, "403 Forbidden\n");
			} else {
				page(browser, pages, pos);
			}
		} else if (strcmp(command, "BACKWARD") == 0) {
			backward(browser, out);
		} else if (strcmp(command, "FORWARD") == 0) {
			forward(browser, out);
		} else if (strcmp(command, "PRINT_HISTORY") == 0) {
			char *number = strtok(NULL, " ");
			int new_id = atoi(number);
			if (existent_tab_check(browser, new_id) == 0) {
				fprintf(out, "403 Forbidden\n");
			} else {
				print_history(browser, new_id, out);
			}
		}
		cnt++;
	}
	free_browser(browser); free_pages(pages, nr_pages);
	fclose(in); fclose(out);
	return 0;
}
