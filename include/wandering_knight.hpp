#pragma once

#include <iostream>
#include "npc.hpp"

struct WanderingKnight : public NPC {
 public:
  WanderingKnight(int _x, int _y, const std::string& _name);
  WanderingKnight(std::istream& is);

  bool Accept(std::shared_ptr<Visitor> visitor) override;

  void Print() const override;

  void Save(std::ostream& os) const override;
};
