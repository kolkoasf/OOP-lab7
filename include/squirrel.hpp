#pragma once

#include <iostream>
#include "npc.hpp"

struct Squirrel : public NPC {
 public:
  Squirrel(int _x, int _y, const std::string& _name);
  Squirrel(std::istream& is);

  bool Accept(std::shared_ptr<Visitor> visitor) override;

  void Print() const override;

  void Save(std::ostream& os) const override;
};
