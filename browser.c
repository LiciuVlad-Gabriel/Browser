#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct page
{
    int id;
    char url[50];
    char *description;
};

struct stack
{
    struct page *page;
    struct stack *next;
};

struct tab
{
    int id;
    struct page *currentPage;
    struct stack *backwardStack;
    struct stack *forwardStack;
};

struct tabslist
{
    struct tab *tab_data;
    struct tabslist *next;
    struct tabslist *prev;
};

struct browser
{
    struct tab *current;
    struct tabslist *list;
};
int isEmptyStack(struct stack *s)
{
    return s == NULL;
}
void push(struct stack **s, struct page *page)
{
    struct stack *nou = (struct stack *)malloc(sizeof(struct stack));
    if (nou == NULL)
        return;

    nou->page = page;
    nou->next = *s;
    *s = nou;
}
struct page *pop(struct stack **s)
{
    if (*s == NULL)
        return NULL;
    struct stack *temp = *s;
    struct page *pop = temp->page;
    *s = temp->next;
    free(temp);
    return pop;
}
struct page *create_page(int id, char *url, char *description)
{
    struct page *nou = (struct page *)malloc(sizeof(struct page));
    if (nou == NULL)
        return NULL;
    nou->id = id;
    // am folosit strncpy in loc de strcpy ca sa fiu sigur ca functioneaza chiar si daca nu are \0
    strncpy(nou->url, url, 50);
    nou->url[49] = '\0';

    int len = strlen(description);
    nou->description = (char *)malloc(len + 1);
    if (nou->description == NULL)
    {
        free(nou);
        return NULL;
    }
    strcpy(nou->description, description);
    return nou;
}
struct tab *init_tab(int id, struct page *defpage)
{
    struct tab *nou = (struct tab *)malloc(sizeof(struct tab));
    if (nou == NULL)
        return NULL;
    nou->id = id;
    nou->currentPage = defpage;
    nou->backwardStack = NULL;
    nou->forwardStack = NULL;
    return nou;
}
// initializeaza browserul cu un tab care are default o pagina predefinita
struct browser init_browser(struct page *defpage)
{
    struct browser google;
    struct tabslist *sentinel, *tab;
    sentinel = malloc(sizeof(struct tabslist));
    tab = malloc(sizeof(struct tabslist));
    sentinel->tab_data = NULL;
    tab->tab_data = init_tab(0, defpage); // initializez primul tab cu id=0 si defpage prefdefinit
    sentinel->next = tab;
    sentinel->prev = tab;
    tab->next = sentinel;
    tab->prev = sentinel;
    google.list = sentinel;
    google.current = tab->tab_data;
    return google;
}
void NEW_TAB(struct browser *browser, int id, struct page *defpage)
{
    struct tabslist *nou = (struct tabslist *)malloc(sizeof(struct tabslist));
    if (nou == NULL)
        return;
    // initializez un tab nou si apoi fac legaturile
    nou->tab_data = init_tab(id, defpage);
    nou->next = browser->list;
    nou->prev = browser->list->prev;
    browser->list->prev->next = nou;
    browser->list->prev = nou;
    browser->current = nou->tab_data;
}
// itereaza prin stack si dau free la memorie
void free_stack(struct stack **s)
{
    while (*s)
    {
        struct stack *temp = *s;
        *s = (*s)->next;
        free(temp);
    }
}
struct tabslist *Find_CurrentTab(struct browser *browser)
{
    // verifica daca lista este goala sau daca este in santinela
    if (browser->list == NULL || browser->list->next == browser->list)
        return NULL;
    struct tabslist *temp = browser->list->next;
    // itereza pana ajunge la santinela sau la browserul curent
    while (temp->tab_data != NULL && temp->tab_data != browser->current)
    {
        temp = temp->next;
    }
    return temp;
}
void CLOSE(struct browser *browser, FILE *out)
{
    if (browser->current->id == 0)
    {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    // gaseste tabul curent
    struct tabslist *temp = Find_CurrentTab(browser);
    // face legatura dintre tabul anterior celui curent si tabul urmator pentu a sterge tabul
    browser->current = temp->prev->tab_data;
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    // elibereza memoria
    free_stack(&temp->tab_data->backwardStack);
    free_stack(&temp->tab_data->forwardStack);
    free(temp->tab_data);
    free(temp);
}
void OPEN(struct browser *browser, int id, FILE *out)
{
    struct tabslist *temp = browser->list->next;
    // itereaza cat timp nu ajunge in santinela sau pana cand gaseste tabul cu id-ul cerut
    while (temp->tab_data != NULL && temp->tab_data->id != id)
    {
        temp = temp->next;
    }
    // verifica daca exista
    if (temp->tab_data != NULL)
        browser->current = temp->tab_data;
    else
        fprintf(out, "403 Forbidden\n");
}
void NEXT(struct browser *browser)
{
    struct tabslist *temp = Find_CurrentTab(browser);
    // verifica urmatorul tab din lista nu este santinela
    if (temp->next->tab_data != NULL)
        browser->current = temp->next->tab_data;
    else
        browser->current = temp->next->next->tab_data;
}
void PREV(struct browser *browser)
{
    struct tabslist *temp = Find_CurrentTab(browser);
    // verifica daca tabul anterior nu este santinela
    if (temp->prev->tab_data != NULL)
        browser->current = temp->prev->tab_data;
    else
        browser->current = temp->prev->prev->tab_data;
}
// inlocuieste pagina curenta cu o noua pagina
void PAGE(struct tab **current, struct page pages[], int page_id, int nrPag, FILE *out)
{
    int i = 0, cnt = 0; // cnt este folosit pe post de bool si arata daca pagina a fost gasita
    for (i = 0; i <= nrPag; i++)
    {
        if (pages[i].id == page_id)
        {
            cnt = 1;
            break;
        }
    }
    // verifica daca pagina a fost gasita
    if (cnt == 0)
    {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    // verifica daca exista pagina din tabul curent
    if ((*current)->currentPage)
        push(&(*current)->backwardStack, (*current)->currentPage);
    free_stack(&(*current)->forwardStack);
    (*current)->forwardStack = NULL;
    (*current)->currentPage = &pages[i];
}
void PRINT(struct browser *browser, FILE *out)
{
    fprintf(out, "%d", browser->current->id);
    struct tabslist *temp = Find_CurrentTab(browser);
    temp = temp->next; // gasesc tabul curent in lista si iterez o data ca sa o iau de la urmatorul
    // itereaza pana la santinela
    while (temp->tab_data != NULL)
    {
        fprintf(out, " %d", temp->tab_data->id);
        temp = temp->next;
    }
    temp = temp->next; // este in santinela iterez o data
    // iterez pana la tabul initial
    while (temp->tab_data->id != browser->current->id)
    {
        fprintf(out, " %d", temp->tab_data->id);
        temp = temp->next;
    }
    fprintf(out, "\n");
    fprintf(out, "%s", browser->current->currentPage->description);
}
void BACKWARD(struct tab **current, FILE *out)
{
    if (isEmptyStack((*current)->backwardStack))
    {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    // duc currentPage in forwardStack
    push(&(*current)->forwardStack, (*current)->currentPage);
    // scot din BackwardStack si il pun in currentPage
    (*current)->currentPage = pop(&(*current)->backwardStack);
}
void FORWARD(struct tab **current, FILE *out)
{
    if (isEmptyStack((*current)->forwardStack))
    {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    // duc currentPage in backwardStack
    push(&(*current)->backwardStack, (*current)->currentPage);
    // scot din forwardStack si o pun in currentPage
    (*current)->currentPage = pop(&(*current)->forwardStack);
}
struct tabslist *find_idtab(struct tabslist *list, int id)
{
    // verifica daca lista este goala sau daca este in santinela
    if (list == NULL || list->next == list)
        return NULL;
    list = list->next;
    // itereza pana ajunge la santinela sau la browserul curent
    while (list->tab_data != NULL && list->tab_data->id != id)
    {
        list = list->next;
    }
    // verifica daca lista a ajuns in santinela(adica nu a gasit tabul cu id-ul specificat)
    if (list->tab_data == NULL)
        return NULL;
    else
        return list;
}
// Afiseaza invers stiva
void AfiInv(struct stack *forwardstack, FILE *out)
{
    if (forwardstack != NULL)
    {
        AfiInv(forwardstack->next, out);
        fprintf(out, "%s\n", forwardstack->page->url);
    }
}
// Afiseaza ordonat stiva
void AfiOrd(struct stack *backwardstack, FILE *out)
{
    if (backwardstack != NULL)
    {
        fprintf(out, "%s\n", backwardstack->page->url);
        AfiOrd(backwardstack->next, out);
    }
}
void PRINT_HISTORY(struct tabslist *list, int tab_id, FILE *out)
{
    struct tabslist *tab = find_idtab(list, tab_id);
    if (tab == NULL)
    {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    AfiInv(tab->tab_data->forwardStack, out);
    fprintf(out, "%s\n", tab->tab_data->currentPage->url);
    AfiOrd(tab->tab_data->backwardStack, out);
}
int main()
{
    int tab_id = 0; // pastrez in aceasta variabila numarul de taburi
    FILE *in = fopen("tema1.in", "r");
    FILE *out = fopen("tema1.out", "w");
    struct page *defpage = create_page(0, "https://acs.pub.ro/", "Computer Science\n");
    struct browser google = init_browser(defpage);
    int nrpag;
    struct page pages[51];
    pages[0] = *defpage;
    fscanf(in, "%d", &nrpag);
    for (int i = 1; i <= nrpag; i++)
    {
        fscanf(in, "%d", &pages[i].id);
        fgetc(in); // scap din buffer de \n
        fgets(pages[i].url, 50, in);
        // pun la final la url \0
        pages[i].url[strlen(pages[i].url) - 1] = '\0';
        pages[i].description = NULL;
        size_t len = 0;
        ssize_t read;
        // page[i].description este reallocat la marimea potrivita de functia getline()
        read = getline(&pages[i].description, &len, in);
    }
    int nrop;
    fscanf(in, "%d", &nrop);
    for (int i = 0; i < nrop; i++)
    {
        char operatie[15];
        while (fscanf(in, "%s", operatie) != EOF)
        {
            if (strcmp(operatie, "NEW_TAB") == 0)
            {
                ++tab_id;
                NEW_TAB(&google, tab_id, defpage);
            }
            else if (strcmp(operatie, "CLOSE") == 0)
            {
                CLOSE(&google, out);
            }
            else if (strcmp(operatie, "OPEN") == 0)
            {
                int open_id;
                fscanf(in, "%d", &open_id);
                OPEN(&google, open_id, out);
            }
            else if (strcmp(operatie, "NEXT") == 0)
            {
                NEXT(&google);
            }
            else if (strcmp(operatie, "PREV") == 0)
            {
                PREV(&google);
            }
            else if (strcmp(operatie, "PAGE") == 0)
            {
                int page_id;
                fscanf(in, "%d", &page_id);
                PAGE(&google.current, pages, page_id, nrpag, out);
            }
            else if (strcmp(operatie, "BACKWARD") == 0)
            {
                BACKWARD(&google.current, out);
            }
            else if (strcmp(operatie, "FORWARD") == 0)
            {
                FORWARD(&google.current, out);
            }
            else if (strcmp(operatie, "PRINT") == 0)
            {
                PRINT(&google, out);
            }
            else if (strcmp(operatie, "PRINT_HISTORY") == 0)
            {
                int id;
                fscanf(in, "%d", &id);
                PRINT_HISTORY(google.list, id, out);
            }
        }
    }
    fclose(in);
    fclose(out);
}