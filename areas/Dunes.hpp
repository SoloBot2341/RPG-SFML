#ifndef DunesHPP
#define DunesHPP
#include "../Area.hpp"

class Dunes : public Area
{
  private:
  public:
    Dunes();
    std::string getTransition() override;
};

#endif