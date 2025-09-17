#include <Solutions.hpp>

#include <cstdlib>
#include <ctime>
#include <iostream>

using std::to_string;
using namespace Sudoku;

const string chars[] = {"B", "R", "C"};

FullHouseSolver solver;
CrossHatchSolver solver2;
NakedSingleSolver solver3;
HiddenTupleSolver solver4;
NakedTupleSolver solver5;
LockedCandidSolver solver6;
FishSolver solver7;
CheatSolver solver8;
ColorSolver solver9;

int main() {
    long long seed = time(0) + clock();
    // long long seed = 1734518908;
    printf("Seed: %lld\n", seed);
    srand(seed);

    int size = 9;
    Board board(size);

    printf("Creating Puzzle ... \n");
    board.fill();
    board.removeCells(400);
    // board.exportSVG("Puzzle.svg");
    board.exportBIN("Puzzle.bin");
    // board.importBIN("Puzzle.bin");

    printf("Initiating Solver ... \n");
    system("rm Steps/*.svg");

    int ind = 0;
    board.exportSVG("Steps/" + to_string(ind++) + "_original.svg");

    printf("Solving without Pencil Marks ... \n");
    bool useCrossHatch = false, useNakedSingle = false;
    bool shouldExport = true;

    while (true) {
    start:
        if (board.isValid()) {
            printf("Done!!\n");
            return 0;
        }

        for (int i = 0; i < 3; ++i) {
            Result result = solver.step(board, i);
            if (result.progress()) {
                result.apply(ind++, shouldExport);
                goto start;
            }
        }

        if (!useCrossHatch) {
            useCrossHatch = true;
            printf("Trying the Cross Hatching technique ...\n");
        }

        for (int i = 0; i < 3; ++i) {
            Result result = solver2.step(board, i);
            if (result.progress()) {
                result.apply(ind++, shouldExport);
                goto start;
            }
        }

        if (!useNakedSingle) {
            useNakedSingle = true;
            printf("Trying the Naked Single technique ...\n");
        }

        Result result = solver3.step(board);
        if (result.progress()) {
            result.apply(ind++, shouldExport);
            goto start;
        }

        break;
    };

    if (board.isValid()) {
        printf("Done!!\n");
        return 0;
    }

    printf("Solving with Pencil Marks ... \n");
    board.fillPencils();
    Result resultP(board, "Put_Pencil_Marks");
    resultP.addStep(Result::Step());
    resultP.apply(ind++, shouldExport);

    int len = size / 2 + 1;
    vector<bool> hiddenTuples(len, false), nakedTuples(len, false), fish(len, false);
    bool useLockedCandid = false, useCheat = false;

    while (true) {
    start2:
        Result resultS = solver9.step(board);
        if (resultS.progress()) {
            printf("Simple Coloring\n");
            resultS.apply(ind++, shouldExport);
            goto start2;
        }

        if (!nakedTuples[1]) {
            nakedTuples[1] = true;
            printf("Trying the Naked Single technique with Pencil Marks ...\n");
        }

        Result resultN = solver5.step(board, 1, 0);
        if (resultN.progress()) {
            resultN.apply(ind++, shouldExport);
            goto start2;
        }

        if (!hiddenTuples[1]) {
            hiddenTuples[1] = true;
            printf("Trying the Hidden Single technique with Pencil Marks ...\n");
        }

        for (int i = 0; i < 3; ++i) {
            Result result = solver4.step(board, 1, i);
            if (result.progress()) {
                result.apply(ind++, shouldExport);
                goto start2;
            }
        }

        if (!useLockedCandid) {
            useLockedCandid = true;
            printf("Trying the Locked Candidates technique with Pencil Marks ...\n");
        }

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (i == 0 && j == 0 || i != 0 && j != 0)
                    continue;

                Result result = solver6.step(board, i, j);
                if (result.progress()) {
                    result.apply(ind++, shouldExport);
                    goto start2;
                }
            }
        }

        // int maxTupleSize = size - 1;
        int maxTupleSize = board.maxTupleSize();
        for (int i = 2; i <= maxTupleSize; ++i) {
            if (!hiddenTuples[i]) {
                hiddenTuples[i] = true;
                printf("Trying the Hidden Tuple technique with Pencil Marks of size %d ...\n", i);
            }

            for (int j = 0; j < 3; ++j) {
                Result result = solver4.step(board, i, j);
                if (result.progress()) {
                    printf("Tuple Size: %d, Type: Hidden\n", i);
                    result.apply(ind++, shouldExport);
                    goto start2;
                }
            }

            if (!nakedTuples[i]) {
                nakedTuples[i] = true;
                printf("Trying the Naked Tuple technique with Pencil Marks of size %d ...\n", i);
            }

            for (int j = 0; j < 3; ++j) {
                Result result = solver5.step(board, i, j);
                if (result.progress()) {
                    printf("Tuple Size: %d, Type: Naked\n", i);
                    result.apply(ind++, shouldExport);
                    goto start2;
                }
            }
        }

        maxTupleSize = board.maxTupleSize();
        for (int i = 2; i <= maxTupleSize; ++i) {
            if (!fish[i]) {
                fish[i] = true;
                printf("Trying the Fish technique with Pencil Marks of size %d ...\n", i);
            }

            for (int j = 1; j < 3; ++j) {
                Result result = solver7.step(board, i, j);
                if (result.progress()) {
                    printf("Tuple Size: %d, Type: Fish\n", i);
                    result.apply(ind++, shouldExport);
                    goto start2;
                }
            }
        }

        break;
    }

    if (!useCheat) {
        useCheat = true;
        printf("Last Resort: Cheating ...\n");
    }

    Result resultC = solver8.step(board);
    if (resultC.progress()) {
        resultC.apply(ind++, shouldExport);
        goto start2;
    }

    if (board.isValid()) {
        printf("Done!!\n");
        return 0;
    }

    printf("Solving with Bruteforce ... \n");
    board.solve();
    board.exportSVG("Steps/" + to_string(ind++) + "_BRUTE.svg");

    printf("Done!!\n");
    return 0;
}

// int main() {
//     srand(time(0) + clock());

//     int size = 9;
//     JigsawBoard board(size);

//     printf("Generating Regions ... \n");
//     board.randRegions();

//     printf("Filling Board ... \n");
//     board.fill();

//     printf("Removing Cells ... \n");
//     board.removeCells(30);

//     printf("Exporting ... \n");
//     board.exportSVG("jigsaw.svg");

//     printf("Done!!\n");
//     return 0;
// }
