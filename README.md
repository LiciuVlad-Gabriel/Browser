Biblioteci:
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
Functii:
    isEmptyStack(struct stack *s)
        verifica daca stiva este goala
    void push(struct stack **s, struct page *page)
        creeaza un nou nod stiva ii atribuie pagina si il aloca stiva
    struct page *pop(struct stack **s)
        scoate nodul din varful stivei si returneaza pagina atribuita lui
    struct page *create_page(int id, char *url, char *description)
        creeaza o noua pagina
    struct tab *init_tab(int id, struct page *defpage)
        initializeaza un tab cu pagina default
    struct browser init_browser(struct page *defpage)
        initializeaza browserul cu un tab cu pagina default si santinela
    void NEW_TAB(struct browser *browser, int id, struct page *defpage)
        creeaza un tab nou se foloseste de functia init_tab()
    void free_stack(struct stack **s)
        itereaza prin stack si dau free la memorie
    struct tabslist *Find_CurrentTab(struct browser *browser)
        verifica daca lista este goala sau daca este in santinela returneaza NULL
        itereza pana ajunge la santinela sau la browserul curent
    void CLOSE(struct browser *browser, FILE *out)
        gaseste tabul curent
        daca este cel cu id 0 printeaza erroare
        face legatura dintre tabul anterior celui curent si tabul urmator pentu a sterge tabul
        elibereza memoria
    void OPEN(struct browser *browser, int id, FILE *out)
        itereaza prin lista cat timp nu ajunge in santinela sau pana cand gaseste tabul cu id-ul cerut
        verifica daca tabul exista daca da il inlocuieste tabul curent al browserului altfel da eroare
    void NEXT(struct browser *browser)
        trece in urmatorul tab si sare peste santinela
    void PREV(struct browser *browser)
        trece in tabul anterior si sare peste santinela
    void PAGE(struct tab **current, struct page pages[], int page_id, int nrPag, FILE *out)
        cnt este folosit pe post de bool si arata daca pagina a fost gasita
        trimite eroare daca pagina nu a fost gasita
        verifica daca exista pagina din tabul curent
    void PRINT(struct browser *browser, FILE *out)
    void BACKWARD(struct tab **current, FILE *out)
    void FORWARD(struct tab **current, FILE *out)
    struct tabslist *find_idtab(struct tabslist *list, int id)
    void AfiInv(struct stack *forwardstack, FILE *out)
        Afiseaza invers stiva    
    void AfiOrd(struct stack *backwardstack, FILE *out)
        Afiseaza ordonat stiva
    void PRINT_HISTORY(struct tabslist *list, int tab_id, FILE *out)
    
    