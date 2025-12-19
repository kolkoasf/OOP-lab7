#include "wandering_knight.hpp"

WanderingKnight::WanderingKnight(int _x, int _y, const std::string& _name)
    : NPC(WanderingKnightType, _x, _y, _name) {
}

WanderingKnight::WanderingKnight(std::istream& is) : NPC(WanderingKnightType, is) {
}

bool WanderingKnight::Accept(std::shared_ptr<Visitor> visitor) {
  return visitor->VisitWanderingKnight(
      std::static_pointer_cast<WanderingKnight>(shared_from_this()));
}

void WanderingKnight::Print() const {
  std::cout << "WanderingKnight: " << *this << std::endl;
}

void WanderingKnight::Save(std::ostream& os) const {
  os << 4 << " " << x << " " << y << " " << name << std::endl;
}
