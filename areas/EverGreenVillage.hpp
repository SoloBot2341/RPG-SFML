#ifndef EVG_HPP
#define EVG_HPP
#include "../Area.hpp"

class EverGreenVillage : public Area
{
  private:
  public:
    EverGreenVillage();
    std::string getTransition() override;
};

#endif