#include <stdio.h>
#include <stdlib.h>

#include "square.h"
#include "board.h"

/**
 * @brief Initializes the board object that will be used throughout the game.
 * 
 * @param None
 * 
 * @return Pointer to the board object.
 */
Board* initBoard(void)
{
    Board* newBoard = malloc(sizeof(Board));

    if (newBoard != NULL)
    {
        newBoard->blackKing = 1ULL << E8;
        newBoard->blackQueen = 1ULL << D8;
        newBoard->blackRooks = (1ULL << A8) | (1ULL << H8);
        newBoard->blackKnights = (1ULL << B8) | (1ULL << G8);
        newBoard->blackBishops = (1ULL << C8) | (1ULL << F8);
        newBoard->blackPawns = 0xFFULL << A7;

        newBoard->whiteKing = 1ULL << E1;
        newBoard->whiteQueen = 1ULL << D1;
        newBoard->whiteRooks = (1ULL << A1) | (1ULL << H1);
        newBoard->whiteKnights = (1ULL << B1) | (1ULL << G1);
        newBoard->whiteBishops = (1ULL << C1) | (1ULL << F1);
        newBoard->whitePawns = 0xFFULL << A2;
    }

    return newBoard;
}

/**
 * @brief Print the composite board state representation to stdout.
 * 
 * @param Pointer to the board object.
 * 
 * @return None.
 */
void printBoardState(const Board* board)
{
    if (board == NULL)
    {
        fprintf(stderr, "Error: Board pointer is NULL.\n");
        return;
    }
    
    const struct 
    { 
        uint64_t piece; 
        char symbol; 
    } pieces[] = 
    {
        {board->whiteKing, 'k'}, 
        {board->whiteQueen, 'q'}, 
        {board->whiteRooks, 'r'},
        {board->whiteKnights, 'n'}, 
        {board->whiteBishops, 'b'}, 
        {board->whitePawns, 'p'},

        {board->blackKing, 'K'}, 
        {board->blackQueen, 'Q'}, 
        {board->blackRooks, 'R'},
        {board->blackKnights, 'N'}, 
        {board->blackBishops, 'B'}, 
        {board->blackPawns, 'P'}
    };

    const size_t num_pieces = sizeof(pieces) / sizeof(pieces[0]);

    printf("\n");
    for (int rank = NUM_RANKS - 1; rank >= 0; --rank)
    {
        printf("%d ", rank+1);
        
        for (int file = 0; file < NUM_FILES; ++file)
        {
            const uint64_t squareMask = 1ULL << (rank * NUM_FILES + file);
            char symbol = '.';
            
            for (size_t i = 0; i < num_pieces; ++i)
            {
                if (pieces[i].piece & squareMask)
                {
                    symbol = pieces[i].symbol;
                    break;
                }
            }
            printf(" %c", symbol);
        }
        printf("\n");
    }
    printf("\n   A B C D E F G H\n");
}

int main(void)
{
    printf("Welcome to gcchess-engine!\n");
    printf("Initializing board...\n");

    Board* BoardState = initBoard();

    if (BoardState == NULL)
    {
        fprintf(stderr, "Failed to initialize the board. Exiting...\n");
        return EXIT_FAILURE;
    }

    printf("Board initialized.\n");
    
    printBoardState(BoardState);

    return EXIT_SUCCESS;
}