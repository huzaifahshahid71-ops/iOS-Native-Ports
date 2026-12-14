// The daily seed's results board, one fetch for every place that shows it (daily.cpp owns it): the Daily seed
// row's board and This week's Daily seed block (this_week.cpp) show the same answer. Before 0.6.0 This week
// fetched the day on its own and kept its own copy: the time a player had just sent never reached it.
#pragma once

#include <string>
#include <vector>

struct PortDailyBoardLine {
  unsigned long long ms = 0;
  std::string name; // UTF-8
};

struct PortDailyBoardView {
  bool asked = false;  // a fetch was ever asked for (this run)
  bool busy = false;   // one is under way
  bool failed = false; // the last one failed (its error kept by daily.cpp)
  int date = 0;        // the day the answer is of (YYYYMMDD), 0 none yet
  int count = 0;       // finished that day
  int rank = 0;        // this player's place, 0 none
  std::vector<PortDailyBoardLine> top;
};

// the board as it stands (a copy, under daily.cpp's lock)
void portDailyBoardView(PortDailyBoardView* out);
// the day's board fetched again (nothing sent); a fetch under way already: nothing more
void portDailyBoardAsk(int date);
