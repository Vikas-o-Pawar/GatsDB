#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// part 1
typedef struct InputBuffer {
    char* buffer; 
    size_t buffer_length;
    size_t input_length;
} InputBuffer;


// part 2
typedef enum {
    META_COMMAND_SUCCESS,
    META_COMMAND_UNRECOGNIZED_COMMAND
} MetaCommandResult;

typedef enum {
    PREPARE_SUCCESS,
    PREPARE_UNRECOGNIZED_STATEMENT
} PreparedResult;


typedef enum {
    STATEMENT_INSERT,
    STATEMENT_SELECT
} StatementType;

typedef struct Statement {
    StatementType type;
} Statement;

// part 1
InputBuffer* new_Input_Buffer() {
    InputBuffer* inputBuffer = (InputBuffer*) malloc(sizeof(InputBuffer));
    
    inputBuffer->buffer = NULL;
    inputBuffer->buffer_length = 0;
    inputBuffer->input_length = 0;

    return inputBuffer;
}

void print_prompt() {
    printf("db > ");
}

ssize_t getline(char **lineptr, size_t *n, FILE *stream);


void readInput(InputBuffer *inputBuffer) {
    ssize_t bytes_read = getline(&(inputBuffer->buffer), &(inputBuffer->buffer_length), stdin);

    if(bytes_read <= 0) {
        printf("Invalid input");
        exit(EXIT_FAILURE);
    }

    inputBuffer->buffer[bytes_read - 1] = 0;
    inputBuffer->input_length = bytes_read - 1;
}

void close_input_buffer(InputBuffer *inputBuffer) {
    free(inputBuffer->buffer);
    free(inputBuffer);
}

// part 2
MetaCommandResult do_meta_command(InputBuffer *inputBuffer) {
    if(strcmp(inputBuffer->buffer, ".exit") == 0) {
        exit(EXIT_SUCCESS);
    } else {
        return META_COMMAND_UNRECOGNIZED_COMMAND;
    }
}

PreparedResult prepare_statement(InputBuffer *inputBuffer, Statement *statement) {
    // if the keyword typed is 'insert\n'

    if(strncmp(inputBuffer->buffer, "insert", 6) == 0) {
        statement->type = STATEMENT_INSERT;
        return PREPARE_SUCCESS;
    }

    if(strcmp(inputBuffer->buffer, "select") == 0) {
        statement->type = STATEMENT_SELECT;
        return PREPARE_SUCCESS;
    }

    return PREPARE_UNRECOGNIZED_STATEMENT;
}

void execute_statement(Statement *statement) {
    switch(statement->type) {
        case(STATEMENT_INSERT):
            printf("This is an insertion statement. \n");
            break;
        case(STATEMENT_SELECT):
            printf("This is a selection statement. \n");
            break;
    }
}

int main() {
    
    InputBuffer  *inputBuffer = new_Input_Buffer();

    while(true) {
        print_prompt();
        readInput(inputBuffer);
        

        // meta commands have '.' as beginning
        // they are not recognized by the database internally
        if(inputBuffer->buffer[0] == '.') {
            // we use meta command
            switch(do_meta_command(inputBuffer)) {
                case META_COMMAND_SUCCESS:
                    continue;
                case META_COMMAND_UNRECOGNIZED_COMMAND:
                    printf("Unrecognised command %s ", inputBuffer->buffer);
                    continue;
            }
        }


        Statement statement;

        switch(prepare_statement(inputBuffer, &statement)) {
            case(PREPARE_SUCCESS):
                break;
            case(PREPARE_UNRECOGNIZED_STATEMENT):
                printf("Unrecognized command %s \n", inputBuffer->buffer);
                continue;
        }

        execute_statement(&statement);
        printf("executed \n");
    }
}