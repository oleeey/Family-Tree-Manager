#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 1000
#define MAX_LINE_LEN 1000
#define ARR_SIZE 10000

typedef struct Person 
{ 
  char name[MAX_NAME_LEN];
  int id;
  struct Person *parent1;
  struct Person *parent2;
  struct Person *next;
} Person;

typedef enum _Command_
{
  HELP = 1,
  ADD = 2,
  LIST = 3,
  CONNECT = 4,
  RENAME = 5,
  DELETE = 6,
  DRAW_ALL = 7,
  DRAW = 8,
  RELATIONSHIP = 9,
  PRUNE = 10,
  QUIT = 11,
  NOT_A_COMMAND = 12,
  END_OF_FILE = 13,
} Command;

typedef enum _Validity_
{
  VALID = 1,
  INVALID = 2
} Validity;

char* ReadTerminal(void);
char* GetCommand(Person* head, Command* selected_command);
int checkParameters(char* input);
Validity checkValidity(Person* head, Command command, char* input);
Validity checkIfIdExists(Person* head, char* params);
Person* createPerson(char* name, int id);
void connectPerson(int id_1, char* relation, int id_2, Person* head);
int getAllAncestors(Person* head, Person*** ancestors, int* ancestors_size);
int isRelated(Person** ancestors1, Person** ancestors2);
void getRelationship(Person** ancestors1, Person** ancestors2);
int findRelationship(int id_1, int id_2, Person* head, int show_msg);
Person* removePerson(Person* person, Person* head);
int pruneTreeRecursively(Person** head, int* pruned);
void pruneTree(Person** head);
void help(void);
int renamePerson(int id, char* new_name, Person* head);
void listPersons(Person* head);
Person* findPerson(Person* head, int id);
Person* addPerson(Person* head, char* name, int id);
int addRelationship(Person** head, char* child_name, int child_id, char* parent_name, int parent_id);
void trimTrailingWhitespace(char *str);
int readDotFile(const char* filename, Person** head);
int deletePerson(Person *head, int id);
int countPersons(Person *head);
Person** sortPersonsById(Person* head, int* size);
int writeDotFile(const char* filename, Person* head);
int drawAll(Person *head);
void freeMemory(Person* head);
Person* createAndAddPerson(char* name, Person* head);
Person* getLastPerson(Person* head);
int draw(Person *head, int id, char *filename);


int main(int argc, char *argv[])
{
  if (argc > 2) 
  {
    printf("Usage: ./assignment [optional-input-file]\n");
    return 1;
  }
    
  Person* head = NULL;

  if (argc > 1) {
    int exitCode = readDotFile(argv[1], &head);
    if (exitCode != 0) {
      return exitCode;
    }
  }

  
  printf("Welcome to the DYOA Family Tree!\n\n");

  Command selected_command = NOT_A_COMMAND;

  while(1)
  {
    char* parameters = GetCommand(head, &selected_command);

    if(selected_command == HELP)
    {
      help();
      free(parameters);
    }
    else if (selected_command == ADD)
    {
      char* params = strtok(parameters, " ");
      
      params = strtok(NULL, " ");
      char name[100] = "";
      // strcat(name, params);
      
      while(params != NULL)
      {
        strcat(name, params);
        strcat(name, " ");
        params = strtok(NULL, " ");
      }
      trimTrailingWhitespace(name);
      head = createAndAddPerson(name, head);
      printf("Successfully created %s [%d]!\n\n", getLastPerson(head)->name, getLastPerson(head)->id);
      free(parameters);
    }
    else if (selected_command == LIST)
    {
      listPersons(head);
      free(parameters);
    }
    else if (selected_command == CONNECT)
    {
      char* params = strtok(parameters, " ");
      params = strtok(NULL, " ");
      int id1 = atoi(params);
      params = strtok(NULL, " ");
      char* relation = params;
      params = strtok(NULL, " ");
      int id2 = atoi(params);

      connectPerson(id1, relation, id2, head);
      free(parameters);
    }
    else if (selected_command == RENAME)
    {
      char* params = strtok(parameters, " ");
      params = strtok(NULL, " ");
      int id = atoi(params);
      params = strtok(NULL, " ");
      char name[100] = "";
      //strcat(name, params);
      /*params = strtok(NULL, " ");
      if(params != NULL)
      {
        strcat(name, " ");
        strcat(name, params);
      }*/
      while(params != NULL)
      {
        strcat(name, params);
        strcat(name, " ");
        params = strtok(NULL, " ");
      }
      trimTrailingWhitespace(name);
  
      renamePerson(id, name, head);
      free(parameters);
    }
    else if (selected_command == DELETE)
    {
      char* params = strtok(parameters, " ");
      params = strtok(NULL, " ");
      int id = atoi(params);

      deletePerson(head, id);
      free(parameters);
    }
    else if (selected_command == DRAW_ALL)
    {
      char* params = strtok(parameters, " ");
      params = strtok(NULL, " ");
      char* file_name = NULL;
      if(params != NULL)
      {
        file_name = params;
        writeDotFile(file_name, head);
      }else{
        drawAll(head);
      }
      
      free(parameters);
    }
    else if (selected_command == DRAW)
    {
      char* params = strtok(parameters, " ");
      params = strtok(NULL, " ");
      int id = atoi(params);
      params = strtok(NULL, " ");
      char* file_name = NULL;
      if(params != NULL)
      {
        file_name = params;
      }
   
      // ADD DRAW COMMAND HERE
      //printf("filename=%s", file_name);
      draw(head, id, file_name);

      free(parameters);
    }
    else if (selected_command == RELATIONSHIP)
    {
      char* params = strtok(parameters, " ");
      params = strtok(NULL, " ");
      int id1 = atoi(params);
      params = strtok(NULL, " ");
      int id2 = atoi(params);

      findRelationship(id1, id2, head, 1);
      free(parameters);
    }
    else if (selected_command == PRUNE)
    {
      pruneTree(&head);
      free(parameters);
    }
    else if (selected_command == QUIT)
    {
      free(parameters);
      freeMemory(head);
      return 0;
    }
    else if (selected_command == END_OF_FILE)
    {
      freeMemory(head);
      return 0;
    }
  }
  return 0;
}

//---------------------------------------------------------------------------------------------------------------------
/// reads the input in the terminal
/// @return the terminal input
char* ReadTerminal(void)
{
  char* read_string = NULL;
  int size = 2;

  read_string = (char*) malloc(size*sizeof(char));
  if (read_string == NULL)
  {
    printf("Error: Out of memory.\n");
    return NULL;
  }
  char value = 0;
  int string_length = 0;

  read_string[0] ='\0';

  while ((value = getchar()) != '\n')
  {
    if (value == EOF)
    {
      free(read_string);
      return "EOF";
    }
    char* temp_array = NULL;
    temp_array = (char*)realloc(read_string,sizeof(char)*(size+string_length));
    if(temp_array == NULL)
    {
      printf("Error: Out of memory.\n");
      free(read_string);
      return NULL;
    }
    read_string = temp_array;
    read_string[string_length] = value;
    read_string[string_length+1] = '\0';
    string_length++;
  }
  return read_string;
}

//---------------------------------------------------------------------------------------------------------------------
/// determines what command was used
/// @param head head of the list
/// @param selected_command command
/// @return the user input
char* GetCommand(Person* head, Command* selected_command)
{
  *selected_command = NOT_A_COMMAND;
  Validity validity = INVALID;

  while(1)
  {
    printf("dyoa> ");

    char* input = ReadTerminal();
    if (input == NULL)
    {
      printf("Error: Out of memory.\n");
      return NULL;
    }
    size_t input_length = strlen(input);
    char* copy = (char*) malloc((input_length + 1) * sizeof(char));
    strcpy(copy, input);

    if (!strncmp("help", input, 4))
    {
      if(checkParameters(copy) == 0)
      {
        *selected_command = HELP;
        free(copy);
        return input;
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if(!strncmp("add", input, 3))
    {
      int param_count = checkParameters(copy);
      if(param_count >= 1)
      {
        *selected_command = ADD;
        free(copy);
        return input;
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if(!strncmp("list", input, 4))
    {
      if(checkParameters(copy) == 0)
      {
        *selected_command = LIST;
        free(copy);
        return input;
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if(!strncmp("connect", input, 7))
    {
      if(checkParameters(copy) == 3)
      {
        char* copy2 = (char*) malloc(100*sizeof(char));
        strcpy(copy2, input);

        *selected_command = CONNECT;
        validity = checkValidity(head, *selected_command, copy2);
        free(copy2);
        if(validity == VALID)
        {
          free(copy);
          return input;
        }
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if(!strncmp("rename", input, 6))
    {
      int param_count = checkParameters(copy);
      if(param_count >= 1)
      {
        char* copy2 = (char*) malloc(100*sizeof(char));
        strcpy(copy2, input);

        *selected_command = RENAME;
        validity = checkValidity(head, *selected_command, copy2);
        free(copy2);
        if(validity == VALID)
        {
          free(copy);
          return input;
        }
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if(!strncmp("delete", input, 6))
    {
      if(checkParameters(copy) == 1)
      {
        char* copy2 = (char*) malloc(100*sizeof(char));
        strcpy(copy2, input);

        *selected_command = DELETE;
        validity = checkValidity(head, *selected_command, copy2);
        free(copy2);
        if(validity == VALID)
        {
          free(copy);
          return input;
        }
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if(!strncmp("draw-all", input, 8))
    {
      int param_count = checkParameters(copy);
      if(param_count == 1)
      {
        char* copy2 = (char*) malloc(100*sizeof(char));
        strcpy(copy2, input);

        *selected_command = DRAW_ALL;
        validity = checkValidity(head, *selected_command, copy2);
        free(copy2);
        if(validity == VALID)
        {
          free(copy);
          return input;
        }
      }
      else if(param_count == 0)
      {
        *selected_command = DRAW_ALL;
        free(copy);
        return input;
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if(!strncmp("draw", input, 4))
    {
      int param_count = checkParameters(copy);
      if(param_count == 2)
      {
        char* copy2 = (char*) malloc(100*sizeof(char));
        strcpy(copy2, input);

        *selected_command = DRAW;
        validity = checkValidity(head, *selected_command, copy2);
        free(copy2);
        if(validity == VALID)
        {
          free(copy);
          return input;
        }
      }
      else if(param_count == 1)
      {
        *selected_command = DRAW;
        free(copy);
        return input;
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if(!strncmp("relationship", input, 12))
    {
      if(checkParameters(copy) == 2)
      {
        char* copy2 = (char*) malloc(100*sizeof(char));
        strcpy(copy2, input);

        *selected_command = RELATIONSHIP;
        validity = checkValidity(head, *selected_command, copy2);
        free(copy2);
        if(validity == VALID)
        {
          free(copy);
          return input;
        }
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if(!strncmp("prune", input, 5))
    {
       if(checkParameters(copy) == 0)
      {
        *selected_command = PRUNE;
        free(copy);
        return input;
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if(!strncmp("quit", input, 4))
    {
      if(checkParameters(copy) == 0)
      {
        *selected_command = QUIT;
        printf("Bye.\n");
        free(copy);
        return input;
      }
      else
      {
        printf("Error: Wrong parameter count.\n\n");
      }
    }
    else if (!strncmp("EOF", input, 3))
    {
      *selected_command = END_OF_FILE;
      free(copy);
      return input;
    }
    free(copy);
    free(input);
    *selected_command = NOT_A_COMMAND;
    
  }
}

//---------------------------------------------------------------------------------------------------------------------
/// checks how many parameters were entered
/// @param input user input
/// @return number of parameters
int checkParameters(char* input)
{
  char* params = strtok(input, " ");
  params = strtok(NULL, " ");
  int params_count = 0;

  while(1)
  {
    if(params == NULL)
    {
      return params_count;
    }
    else
    {
      params = strtok(NULL, " ");
      params_count++;
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------
/// checks the validity of the command
/// @param head head of the list
/// @param command entered command
/// @param input user input
/// @return if the command is valid or not
Validity checkValidity(Person* head, Command command, char* input)
{
  //char* copy = NULL;

  /*if(command == DRAW)
  {
    copy = (char*) malloc(100*sizeof(char));
    strcpy(copy, input);
  }*/

  char* params = strtok(input, " ");
  params = strtok(NULL, " ");
  Person* temp = head;

  if(command == CONNECT)
  {
    int id_1 = atoi(params);
    if(id_1 == 0)
    {
      printf("Error: ID [%s] does not exist. Use 'list' to find all available persons.\n\n",params);
      return INVALID;
    }

    while(1)
    {
      if(temp == NULL)
      {
        printf("Error: ID [%s] does not exist. Use 'list' to find all available persons.\n\n",params);
        return INVALID;
      }
      if(temp->id == id_1)
      {
        break;
      }
      temp = temp->next;
    }
    
    Person* p1 = temp;
    temp = head;

    params = strtok(NULL, " ");
    char* relation = params;
    params = strtok(NULL, " ");

    int id_2 = atoi(params);
    if(id_2 == 0)
    {
      printf("Error: ID [%s] does not exist. Use 'list' to find all available persons.\n\n",params);
      return INVALID;
    }

    while(1)
    {
      if(temp == NULL)
      {
        printf("Error: ID [%s] does not exist. Use 'list' to find all available persons.\n\n",params);
        return INVALID;
      }
      if(temp->id == id_2)
      {
        break;
      }
      //p2
      temp = temp->next;
    }

    if(!strcmp("parent1",relation))
    {
      if((temp->parent1 == p1) || (temp->parent2 == p1))
      {
        printf("Error: Relationship already set.\n");
        return INVALID;
      }
      else
      {
        return VALID;
      }
    }
    else if(!strcmp("parent2",relation))
    {
      if((temp->parent1 == p1) || (temp->parent2 == p1))
      {
        printf("Error: Relationship already set.\n");
        return INVALID;
      }
      else
      {
        return VALID;
      }
    }
    else if(!strcmp("parent1:gp1",relation))
    {
      if (p1->parent1 != NULL)
      {
        if(p1->parent1->parent1 != NULL)
        {
          if(p1->parent1->parent1->id == id_2)
          {
            printf("Error: Relationship already set.\n");
            return INVALID;
          }
          else
          {
            return VALID;
          }
        }
      }
      else
      {
        return VALID;
      }
    }
    else if(!strcmp("parent1:gp2",relation))
    {
      if(p1->parent1->parent2 != NULL)
      {
        if(p1->parent1->parent2->id == id_2)
        {
          printf("Error: Relationship already set.\n");
          return INVALID;
        }
        else
        {
          return VALID;
        }
      }
      else
      {
        return VALID;
      }
    }
    else if(!strcmp("parent2:gp1",relation))
    {
      if(p1->parent2->parent1 != NULL)
      {
        if(p1->parent2->parent1->id == id_2)
        {
          printf("Error: Relationship already set.\n");
          return INVALID;
        }
        else
        {
          return VALID;
        }
      }
      else
      {
        return VALID;
      }
    }
    else if(!strcmp("parent2:gp2",relation))
    {
      if(p1->parent2->parent2 != NULL)
      {
        if(p1->parent2->parent2->id == id_2)
        {
          printf("Error: Relationship already set.\n");
          return INVALID;
        }
        else
        {
          return VALID;
        }
      }
      else
      {
        return VALID;
      }
    }
    else
    {
      printf("Error: The given relation parameter does not exist.\n\n");
      return INVALID;
    }

  }
  else if(command == RENAME || command == DELETE)
  {
    if(checkIfIdExists(head, params) == VALID)
    {
      return VALID;
    }
    else
    {
      return INVALID;
    }
  }
  else if(command == DRAW_ALL)
  {
    return VALID;
  }
  else if(command == DRAW)
  {
     return VALID;
  }
  else if(command == RELATIONSHIP)
  {
    if(checkIfIdExists(head, params) == VALID )
    {
      params = strtok(NULL, " ");
      if(checkIfIdExists(head, params) == VALID)
      {
        return VALID;
      }
      else
      {
        return INVALID;
      }
    }
    else
    {
      return INVALID;
    }
  }
  else
  {
    printf("Something went Wrong");
    return INVALID;
  }
  return INVALID;
}

//---------------------------------------------------------------------------------------------------------------------
/// checks if the id existes in the list
/// @param head head of the list
/// @param params id to find
/// @return if the id exists in the list or not
Validity checkIfIdExists(Person* head, char* params)
{
    int id = atoi(params);
    if(id == 0)
    {
      printf("Error: ID [%s] does not exist. Use 'list' to find all available persons.\n\n",params);
      return INVALID;
    } 

    while(1)
    {
      if(head == NULL)
      {
        printf("Error: ID [%s] does not exist. Use 'list' to find all available persons.\n\n",params);
        return INVALID;
      }
      if(head->id == id)
      {
        return VALID;
      }
      head = head->next;
    }
  }

Person* createPerson(char* name, int id) 
{
  Person* new_person = (Person*)malloc(sizeof(Person));
  if (!new_person) 
  {
    printf("Error: Out of memory.\n");
    return NULL;
  }
  strncpy(new_person->name, name, MAX_NAME_LEN);
  new_person->id = id;
  new_person->parent1 = NULL;
  new_person->parent2 = NULL;
  new_person->next = NULL;
  return new_person;
}

Person* findPerson(Person* head, int id) 
{
  Person* current = head;
  while (current) 
  {
    if (current->id == id)
    {
      return current;
    }
    current = current->next;
  }
  return NULL;
}

Person* addPerson(Person* head, char* name, int id) 
{
  if (findPerson(head, id)) 
  {
    return head;
  } 
  Person* new_person = createPerson(name, id);
  if  (new_person != NULL) {
    new_person->next = head;
    return new_person;
  }
  return head;
}

int addRelationship(Person** head, char* child_name, int child_id, char* parent_name, int parent_id) {
  *head = addPerson(*head, child_name, child_id);
  *head = addPerson(*head, parent_name, parent_id);
  
  Person* child = findPerson(*head, child_id);
  Person* parent = findPerson(*head, parent_id);
  
  if (!child || !parent) 
  {
    return 0;
  }
  if (!child->parent1) 
  {
    child->parent1 = parent;
  } 
  else if (!child->parent2) 
  {
    child->parent2 = parent;
  }
  else 
  {
    printf("Error: Invalid input file content.\n");
    return 4;
  }
  return 0;
}

void trimTrailingWhitespace(char *str) 
{
  if (str == NULL) return;
  int len = strlen(str);
  while (len > 0 && isspace((unsigned char)str[len - 1])) 
  {
    str[len - 1] = '\0';
    len--;
  }
}

int readDotFile(const char* filename, Person** head) 
{
  FILE* file = fopen(filename, "r");
  if (!file) 
  {
    printf("Error: Cannot open file.\n");
    return 3;
  }
  
  char line[MAX_LINE_LEN];
  int in_family_tree = 0;
  
  while (fgets(line, sizeof(line), file)) 
  {
    if (strstr(line, "digraph FamilyTree")) in_family_tree = 1;
    if (!in_family_tree) 
    {
        printf("Error: Invalid input file content.\n");
        freeMemory(*head);
        fclose(file);
        return 4;
    }
    if (line[0] == '}') break;
    
    char child_name[MAX_NAME_LEN], parent_name[MAX_NAME_LEN];
    int child_id = 0, parent_id = 0;
      
      
      
    int result = sscanf(line, "  \"%[^\"]\" -> \"%[^\"]\";", child_name, parent_name);

    if (result == 2) 
    {
      //printf("child_name=%s\n", child_name);
      //printf("parent_name=%s\n", parent_name);
      char *child_id_start = strchr(child_name, '[');
      //printf("child_id_start=%s\n", child_id_start);
      if (child_id_start && sscanf(child_id_start, "[%d]", &child_id) == 1) 
      {
        *child_id_start = '\0';
        trimTrailingWhitespace(child_name);
      } 
      else 
      {
        printf("Error: Invalid input file content.\n");
        freeMemory(*head);
        fclose(file);
        return 4;
      }
      char *parent_id_start = strchr(parent_name, '[');
      //printf("parent_id_start=%s\n", child_id_start);
      if (parent_id_start && sscanf(parent_id_start, "[%d]", &parent_id) == 1) 
      {
        *parent_id_start = '\0';
        trimTrailingWhitespace(parent_name);
      } 
      else 
      {
        printf("Error: Invalid input file content.\n");
        freeMemory(*head);
        fclose(file);
        return 4;
      }
      
      int exitCode = addRelationship(head, child_name, child_id, parent_name, parent_id);
      if (exitCode != 0) {
        freeMemory(*head);
        fclose(file);
        return exitCode;
      }
    }
  }
  fclose(file);
  return 0;
}

int deletePerson(Person *head, int id) 
{
  Person* person = findPerson(head, id);
  if (!person) 
  {
    printf("Error: Person with ID %d not found.\n", id);
    return 1;
  }
  printf("Deleting %s [%d] was successful!\n\n", person->name, person->id);
  strncpy(person->name, "?", MAX_NAME_LEN);
  return 0;
}


int countPersons(Person *head) 
{
  int count = 0;
  while (head) 
  {
    count++;
    head = head->next;
  }
  return count;
}

Person** sortPersonsById(Person* head, int* size) 
{
  *size = countPersons(head);
  Person** array = malloc(*size* sizeof(Person*));
  if (!array) 
  {
    printf("Memory allocation error\n");
    return NULL;
  }

  Person* current = head;
  for (int i = 0; i < *size; i++) 
  {
    array[i] = current;
    current = current->next;
  }

  for (int i = 0; i < *size - 1; i++) 
  {
    for (int j = 0; j < *size - i - 1; j++) 
    {
      if (array[j]->id > array[j + 1]->id) 
      {
        Person *temp = array[j];
        array[j] = array[j + 1];
        array[j + 1] = temp;
      }
    }
  }
  return array;
}


int writeDotFile(const char* filename, Person* head) 
{
  char filename_with_extension[256];
  if (strstr(filename, ".dot") == NULL) 
  {
    snprintf(filename_with_extension, sizeof(filename_with_extension), "%s.dot", filename);
    filename = filename_with_extension;
  }

  FILE *file = fopen(filename, "w");
  if (!file) 
  {
    printf("Error: Could not write file.\n");
    return 1;
  }

  fprintf(file, "digraph FamilyTree\n{\n");
  
  int size;
  Person **sorted = sortPersonsById(head, &size);
  if (sorted == NULL) {
    fclose(file);
    return 1;
  }

  for (int i = 0; i < size; i++) 
  {
    Person *current = sorted[i];
    if (current->parent1) 
    {
      fprintf(file, "  \"%s [%d]\" -> \"%s [%d]\";\n", current->name, current->id, current->parent1->name, current->parent1->id);
    }
    if (current->parent2) 
    {
      fprintf(file, "  \"%s [%d]\" -> \"%s [%d]\";\n", current->name, current->id, current->parent2->name, current->parent2->id);
    }
  }

  fprintf(file, "}\n");
  fclose(file);
  printf("Creating DOT-file was successful!\n\n");

  free(sorted);
  return 0;
}


int drawAll(Person *head) 
{
  int size;
  Person **sorted = sortPersonsById(head, &size);
  if (sorted == NULL) {
    return 1;
  }

  for (int i = 0; i < size; i++) 
  {
      Person *current = sorted[i];
      if (current->parent1) 
      {
        printf("  %s [%d] -> %s [%d]\n", current->name, current->id, current->parent1->name, current->parent1->id);
      }
      if (current->parent2) 
      {
        printf("  %s [%d] -> %s [%d]\n", current->name, current->id, current->parent2->name, current->parent2->id);
      }
  }
  printf("\n");

  free(sorted);
  return 0;
}

int comparePersonsById(const void *a, const void *b) {
  Person *personA = *(Person **)a;
  Person *personB = *(Person **)b;
  return personA->id - personB->id;
}

int collectPersons(Person *person, Person ***persons, int *count, int **printed) {
  if (!person || (*printed)[person->id]) {
    return 1;
  }
  (*printed)[person->id] = 1;

  Person **temp = (Person **)realloc(*persons, (*count + 1) * sizeof(Person *));
    if (!temp) {
      printf("Error: Memory allocation failed.\n");
      return 1;
    }
  *persons = temp;
  if (!*persons) {
    printf("Error: Memory allocation failed.\n");
    return 1;
  }

  (*persons)[(*count)++] = person;

  if (person->parent1) {
    collectPersons(person->parent1, persons, count, printed);
  }
  if (person->parent2) {
    collectPersons(person->parent2, persons, count, printed);
  }
  return 0;
}


int draw(Person *head, int id, char *filename)
{
  Person *root = findPerson(head, id);

  if (!root) 
  {
    printf("Error: ID [%d] does not exist. Use 'list' to find all available persons.\n\n", id);  
    return 1;
  }
  
  Person** persons = NULL;
  int* printed = NULL;
  int count = 0;

  printed = (int*)calloc(1000, sizeof(int));
  if (!printed) {
    printf("Error: Memory allocation failed.\n");
    return 2;
  }

  int exitCode = collectPersons(root, &persons, &count, &printed);
  if (exitCode != 0) {
    return exitCode;
  }
  qsort(persons, count, sizeof(Person*), comparePersonsById);
  
  if (filename) 
  {
      char filename_with_extension[256];
      if (strstr(filename, ".dot") == NULL) 
      {
        snprintf(filename_with_extension, sizeof(filename_with_extension), "%s.dot", filename);
        filename = filename_with_extension;
      }
      //printf("filename=%s", filename_with_extension);
      FILE *file = fopen(filename, "w");
      if (!file) {
        printf("Error: Cannot open file.\n");
        free(persons);
        free(printed);
        return 3;
      }
      fprintf(file, "digraph FamilyTree\n{\n");
      //printRelationships(root, file, printed);
      for (int i = 0; i < count; i++) {
        if (persons[i]->parent1) {
          fprintf(file, "  \"%s [%d]\" -> \"%s [%d]\";\n", persons[i]->name, persons[i]->id, persons[i]->parent1->name, persons[i]->parent1->id);
        }
        if (persons[i]->parent2) {
          fprintf(file, "  \"%s [%d]\" -> \"%s [%d]\";\n", persons[i]->name, persons[i]->id, persons[i]->parent2->name, persons[i]->parent2->id);
        }
      }
      
      fprintf(file, "}\n");
      fclose(file);
      printf("Creating DOT-file was successful!\n\n");
  }
  else 
  {
    for (int i = 0; i < count; i++) {
      if (persons[i]->parent1) {
        printf("  %s [%d] -> %s [%d]\n", persons[i]->name, persons[i]->id, persons[i]->parent1->name, persons[i]->parent1->id);
      }
      if (persons[i]->parent2) {
        printf("  %s [%d] -> %s [%d]\n", persons[i]->name, persons[i]->id, persons[i]->parent2->name, persons[i]->parent2->id);
      }
    }
    printf("\n");
  }
  free(persons);
  free(printed);
  return 0;
}



void freeMemory(Person* head) 
{
  Person* current = head;
  while (current) 
  {
    Person *temp = current;
    current = current->next;
    free(temp);
  }
}

Person* createAndAddPerson(char* name, Person* head)
{
  Person* new_person = calloc(1, sizeof(Person));
  if (new_person == NULL)
  {
    return NULL;
  }
  int curr_id = 0;
  Person* current = head;
  while (current != NULL)
  {
    if (current->id > curr_id)
    {
      curr_id = current->id;
    }
    current = current->next;
  }

  new_person->id = curr_id + 1;
  strncpy(new_person->name, name, MAX_NAME_LEN);
  if (head == NULL)
  {
    return new_person;
  }
  current = head;
  while (current->next != NULL)
  {
    current = current->next;
  }
  current->next = new_person;
  return head;
}


void connectPerson(int id_1, char* relation, int id_2, Person* head)
{
  char* parent1 = "parent1";
  char* parent2 = "parent2";
  char* gp1 = "gp1";
  char* gp2 = "gp2";

  Person* person1 = findPerson(head, id_1);
  Person* person2 = findPerson(head, id_2);

  if (strncmp(relation, parent1, strlen(parent1)) == 0)
  {
    if (strcmp(relation, parent1) == 0)
    {
      // parent1
      person2->parent1 = person1;
    }
    else
    {
      if (person2->parent1 == NULL)
      {
        // create placeholder parent
        head = createAndAddPerson("?", head);
        while (head->next != NULL)
        {
          head = head->next;
        }
        person2->parent1 = head;
        printf("Created unknown parent1 [%d]!\n", head->id);
      }
      if (strncmp(relation + strlen(parent1) + 1, gp1, strlen(gp1)) == 0)
      {
        // parent1:gp1
        person2->parent1->parent1 = person1;
      }
      if (strncmp(relation + strlen(parent1) + 1, gp2, strlen(gp2)) == 0)
      {
        // parent1:gp2
        person2->parent1->parent2 = person1;
      }
    }
  }
  if (strncmp(relation, parent2, strlen(parent2)) == 0)
  {
    if (strcmp(relation, parent2) == 0)
    {
      // parent2
      person2->parent2 = person1;
    }
    else
    {
      if (person2->parent2 == NULL)
      {
        // create placeholder parent
        head = createAndAddPerson("?", head);
        while (head->next != NULL)
        {
          head = head->next;
        }
        person2->parent2 = head;
        printf("Created unknown parent2 [%d]!\n", head->id);
      }
      if (strncmp(relation + strlen(parent2) + 1, gp1, strlen(gp1)) == 0)
      {
        // parent2:gp1
        person2->parent2->parent1 = person1;
      }
      if (strncmp(relation + strlen(parent2) + 1, gp2, strlen(gp2)) == 0)
      {
        // parent2:gp2
        person2->parent2->parent2 = person1;
      }
    }
  }
  printf("Successfully connected %s [%d] as %s of %s [%d]!\n\n", person1->name, person1->id, relation, person2->name, person2->id);
}

int getAllAncestors(Person* head, Person*** ancestors, int* ancestors_size)
{
  if (head == NULL)
  {
    return 0;
  }
  int index = 0;
  while ((*ancestors)[index] != NULL)
  {
    index++;
  }
  if (index >= *ancestors_size)
  {
    *ancestors_size += ARR_SIZE;
    Person** tmp = realloc(*ancestors, *ancestors_size * sizeof(Person*));
    if (tmp == NULL)
    {
      printf("Out of mem!\n");
      return 2;
    }
    *ancestors = tmp;
  }
  (*ancestors)[index] = head;
  (*ancestors)[index + 1] = NULL;
  // printf("%s\n", (*ancestors)[index]->name);
  if (head->parent1 != NULL)
  {
    getAllAncestors(head->parent1, ancestors, ancestors_size);
  }
  if (head->parent2 != NULL)
  {
    getAllAncestors(head->parent2, ancestors, ancestors_size);
  }
  return 0;
}

int isRelated(Person** ancestors1, Person** ancestors2)
{
  int index1 = 0;
  int index2 = 0;
  while (ancestors1[index1] != NULL)
  {
    index2 = 0;
    while (ancestors2[index2] != NULL)
    {
      if (ancestors2[index2] == ancestors1[index1])
      {
        return 1;
      }
      index2++;
    }
    index1++;
  }
  return 0;
}

void getRelationship(Person** ancestors1, Person** ancestors2)
{
  Person* p1 = ancestors1[0];
  Person* p2 = ancestors2[0];
  if ((p1->parent1 != NULL && p1->parent2 != NULL) && (p1->parent1 == p2->parent1 || p1->parent1 == p2->parent2 || p1->parent2 == p2->parent1 || p1->parent2 == p2->parent2))
  {
    printf("%s [%d] is the sibling of %s [%d].\n", p1->name, p1->id, p2->name, p2->id);
  }
  if (p1 == p2->parent1 || p1 == p2->parent2)
  {
    printf("%s [%d] is the parent of %s [%d].\n", p1->name, p1->id, p2->name, p2->id);
  }
  if ((p2->parent1 != NULL && p2->parent2 != NULL) && (p1 == p2->parent1->parent1 || p1 == p2->parent1->parent2 || p1 == p2->parent2->parent1 || p1 == p2->parent2->parent2))
  {
    printf("%s [%d] is the grandparent of %s [%d].\n", p1->name, p1->id, p2->name, p2->id);
  }
  if (p2 == p1->parent1 || p2 == p1->parent2)
  {
    printf("%s [%d] is the child of %s [%d].\n", p1->name, p1->id, p2->name, p2->id);
  }
  if ((p1->parent1 != NULL && p1->parent2 != NULL) && (p2 == p1->parent1->parent1 || p2 == p1->parent1->parent2 || p2 == p1->parent2->parent1 || p2 == p1->parent2->parent2))
  {
    printf("%s [%d] is the grandchild of %s [%d].\n", p1->name, p1->id, p2->name, p2->id);
  }
}

int findRelationship(int id_1, int id_2, Person* head, int show_msg)
{
  int ancestors_size1 = ARR_SIZE;
  int ancestors_size2 = ARR_SIZE;
  Person** ancestors1 = calloc(ancestors_size1, sizeof(Person*));
  Person** ancestors2 = calloc(ancestors_size2, sizeof(Person*));
  if (ancestors1 == NULL || ancestors2 == NULL)
  {
    printf("Out of mem!\n");
    return 2;
  }
  getAllAncestors(findPerson(head, id_1), &ancestors1, &ancestors_size1);
  getAllAncestors(findPerson(head, id_2), &ancestors2, &ancestors_size2);

  Person* p1 = ancestors1[0];
  Person* p2 = ancestors2[0];
  int is_related = 0;
  if (isRelated(ancestors1, ancestors2))
  {
    if (show_msg)
    {
      printf("%s [%d] and %s [%d] are related.\n", p1->name, p1->id, p2->name, p2->id);
      getRelationship(ancestors1, ancestors2);
      printf("\n");
    }
    is_related = 1;
  }
  else
  {
    if (show_msg)
    {
      printf("There is no relationship between %s [%d] and %s [%d].\n\n", p1->name, p1->id, p2->name, p2->id);
    }
  }

  free(ancestors1);
  free(ancestors2);

  return is_related;
}

Person* removePerson(Person* person, Person* head)
{
    if (person == NULL)
    {
      return head;
    }

    if (head == person)
    {
      head = head->next;
    }

    Person* current = head;
    while (current != NULL && current->next != person)
    {
      current = current->next;
    }

    if (current != NULL)
    {
      current->next = person->next;
    }

    current = head;
    while (current != NULL)
    {
      if (current->parent1 == person)
      {
        current->parent1 = NULL;
      }
      if (current->parent2 == person)
      {
        current->parent2 = NULL;
      }
      current = current->next;
    }

    free(person);
    person = NULL;

    return head;
}

int pruneTreeRecursively(Person** head, int* pruned)
{
  if (*head == NULL)
  {
    return 0;
  }

    Person* current = *head;
    while (current != NULL)
    {
      if (current->parent1 == NULL && current->parent2 == NULL && strcmp(current->name, "?") == 0)
      {
        *head = removePerson(current, *head);
        *pruned = 1;
        
        return pruneTreeRecursively(head, pruned);
      }
      current = current->next;
    }

    return 0;
}


void pruneTree(Person** head)
{
  int pruned = 0;
  pruneTreeRecursively(head, &pruned);
  if (pruned)
  {
    printf("Pruning was successful!\n\n");
  }
  else
  {
    printf("Nothing to prune!\n\n");
  }
}

void help(void)
{
  printf("Available commands:\n- help: Display this help message.\n- add <person name>\n  Add a new person to the program\n- list\n  Print all individuals that have been added (or initially imported)\n- connect <id> <relation> <id>\n  Connect a person to another person and specify their relationship\n- rename <id> <new name>\n  Rename an existing person\n- delete <id>\n  Remove an existing person from the family tree\n- draw-all <filename>\n  Write all relationships to the terminal or a DOT file. <filename> is optional\n- draw <id> <filename>\n  Write all ancestors of a person to the terminal or a DOT file. <filename> is optional\n- relationship <id1> <id2>\n  Find out whether a family relationship exists between two individuals\n- prune\n  Remove unknown leaf nodes from tree(s)\n- quit\n  End the program\n\n");
}

int renamePerson(int id, char* new_name, Person* head)
{
  Person* person = findPerson(head, id);
  if (person == NULL) {
    printf("Error: Person with ID %d not found.\n", id);
    return 1;
  }
  printf("Renaming %s [%d] to %s [%d] was successful!\n\n", person->name, person->id, new_name, person->id);
  strncpy(person->name, new_name, MAX_NAME_LEN);
  return 0;
}

int isIsolated(Person *head, Person *target) {
  if (target == NULL) return 1;
  
  if (target->parent1 != NULL || target->parent2 != NULL) {
    return 1;
  }
  
  Person *current = head;
  while (current != NULL) {
    if (current->parent1 == target || current->parent2 == target) {
      return 1;
    }
      current = current->next;
  }
  
  return 0;
}


void listPersons(Person* head) {

  int size = 0;
  Person** sortedList = sortPersonsById(head, &size);

  for(int i = 0; i < size; i++) {
    Person* current = sortedList[i];
    printf("- %s [%d]", current->name, current->id);
    if (isIsolated(head, current) == 0) {
      printf("*");
    }
    
    printf("\n");
    current = current->next;
  }

  if (size > 0) {
    printf("Persons with an asterisk (*) are not connected to any other person.\n\n");
  }else {
    printf("\n");
  }
  free(sortedList);
}

Person* getLastPerson(Person* head)
{
  Person* current = head;
  while (current->next != NULL)
  {
    current = current->next;
  }
  return current;
}



