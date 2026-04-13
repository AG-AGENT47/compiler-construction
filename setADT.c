#include "setADT.h"

SET SET_init(){
    SET s = (SET)malloc(sizeof(set));
    s->length = 0;
    s->arr = NULL;
    return s;
}

int SET_find_elem(SET s, char* val){
    int index = -1;
    if(s==NULL) return index;
    for(int i = 0; i < s->length; i++)
        if(strcmp(s->arr[i].data, val) == 0){
            index = i;
            break;
        }
    return index;
}

SET SET_remove_elem(SET s, char* val){
    SET ss = SET_init();
    for(int i = 0; i < s->length; i++){
        if(strcmp(s->arr[i].data, val) !=0)
            SET_add_elem(ss, s->arr[i].data);
    }
    return ss;
}

void SET_add_elem(SET s, char* val){
    if(SET_find_elem(s, val) == -1){
        s->length++;
        s->arr = (str*)realloc(s->arr, s->length*sizeof(str));
        s->arr[s->length-1].len = strlen(val);
        s->arr[s->length-1].data = (char*)malloc((strlen(val)) * sizeof(char));
        // strcpy(s->arr[s->length-1].data, val);
        for(int i = 0; i < s->arr[s->length-1].len; i++){
            s->arr[s->length-1].data[i] = val[i];
        }
        s->arr[s->length-1].data[s->arr[s->length-1].len] = '\0';
        // printf("Element %s successfully added\n", val);
    }
    // else    
    //     printf("Element %s already exists\n", val);
}

SET SET_union(SET first, SET second){
    SET s = SET_init();
    if(first != NULL)
        for(int i = 0; i < first->length; i++){
            SET_add_elem(s, first->arr[i].data);
        }
    if(second != NULL)
        for(int i = 0; i < second->length; i++){
            SET_add_elem(s, second->arr[i].data);
        }
    return s;
}

SET SET_copy(SET s){
    SET ss = SET_init();
    ss->length = s->length;
    ss->arr = (str*)malloc(ss->length*sizeof(str));
    for(int i = 0; i < s->length; i++){
        ss->arr[i].len = s->arr[i].len;
        ss->arr[i].data = (char*)malloc((s->arr[i].len) * sizeof(char));
        for(int j = 0; j < s->arr[i].len; j++){
            ss->arr[i].data[j] = s->arr[i].data[j];
        }
    }
    return ss;
}

SET SET_intersection(SET first, SET second){
    SET s = SET_init();
    for(int i = 0; i < first->length; i++){
        if(SET_find_elem(second, first->arr[i].data) !=-1)
            SET_add_elem(s, first->arr[i].data);
    }
    return s;
}

bool is_superSET(SET first, SET second){
    for(int i = 0; i < second->length; i++){
        if(SET_find_elem(first, second->arr[i].data) == -1)
            return false;
    }
    return true;
}

void SET_dealloc(SET s){
    if(s == NULL)
        return;
    for(int i = 0; i < s->length; i++)
        free(s->arr[i].data);
    free(s->arr);
    free(s);
}

void SET_print(SET s){
    printf("{");
    int i;
    for(i = 0; i < s->length-1; i++)
        printf("%s, ", s->arr[i].data);
    printf("%s}\n", s->arr[i].data);
    printf("Length: %d\n", s->length);
}