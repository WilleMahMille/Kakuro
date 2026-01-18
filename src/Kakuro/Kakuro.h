#pragma once
#include <vector>
#include <stdio.h>
#include "KakuroBoard.h"


// We will define a kakuro board as a 2d vector of pairs?
// It somewhat makes sense to use a tilemap to determine what kind of tiles things are
// it also makes sense to simply use a 2d integer vector. Using a tilemap makes it easier to
// verify a solution
// So we define the kakuro board as a 2d vector of kakuro tiles and the solution as a
// 2d int vector. Issue with this is that we need a way to distinguish between tiles and what number the tile/row should have.
// Does it make more sense to define these separately?
// I definitely wnat a tilemap, but how to define the summation of the numbers?
// hmmmmmmmmmmmmmmmmm. I think the best way might be to
// We will define a kakuro board as a 2 vecotr, of size N.



// ok i want to overload the kakuroboard and optimize the memory management. Essentially make the board a fixed size,
// and then generate a random integer from 0 to the max integer limit twice for each row. We will generate two integers
// for each row, take the AND operation and then where there are 0:s, we have blocks.
//
// actually how do we make a 3-tier random generator that favorizes 2 of them. Binary is relatively easy. I think the way
// to go might be generate 3 integers, 1 for odd/even and 2 for blocks. Take the AND between the two creating blocks and define that
// as the block. If we want to decrease the number of blocks, we simply add more AND operations with more integers. Each new AND operation
// halves the number of new blocks.
// The max size will be 32x32, but standard will be 10x10 or something.
//
// Does this update the valueMap?
// Or rather, can we make the valueMap more efficient too?
// hmmmmmmmmmmmmmmmmmmmmmm, let's think for a gadamn second now. One more thing to consider actually
// hmmmmmmmmmm we must take maximum and minimum values into considerations when generating. We cannot
// simply all willy nilly generate the tilemap, since we can, for example, not have more than 5 odd and 4 even
// in a row/column before a stop.
// The question that arises then becomes what is required of a kakuro board for it to be solveable?
// Can we instead generate backwards, and start by generating random numbers in the valuemap, ensure no 2 numbers
// next to eachother are the same and add blocks that blocks off when the number sequences start repeating? Another issue is if
// we accidentally create 2 separate kakuro puzzles, and ensuring that the puzzle even is beatable (aka has a start point from which
// all other numbers can be derived). This is turning more and more into a mathematical/algorithm problem rather than a programming challenge.....
//
// can we make something else instead? Maybe something a bit more fun, that rahter uses C++ knowledge rather than mathematically solving what a
// solveable kakuro puzzle is?
//
// Alternatively we can just build the kakuro solver and ignore the generator. I'm fine with that.



class Kakuro {

public:

  Kakuro(int width, int height) : board(width, height) {}
  inline ~Kakuro() { };

  int SetUpBoard();
  void LoadTestBoard();
  inline void PrintBoard(int xOffset = xMenuOffset, int yOffset = yMenuOffset) { board.PrintBoard(xOffset, yOffset); }
  void Solve();

private:
  void PrintSetupMenu();
  void PrintSelection(int row, int col, int xOffset, int yOffset);


  KakuroBoard board;


  // CONSTANTS
  inline static const int xMenuOffset = 1, yMenuOffset = 2;

};
