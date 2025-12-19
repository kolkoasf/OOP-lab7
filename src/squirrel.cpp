#include "squirrel.hpp"

Squirrel::Squirrel(int _x, int _y, const std::string& _name) : NPC(SquirrelType, _x, _y, _name) {
}

Squirrel::Squirrel(std::istream& is) : NPC(SquirrelType, is) {
}

bool Squirrel::Accept(std::shared_ptr<Visitor> visitor) {
  return visitor->VisitSquirrel(std::static_pointer_cast<Squirrel>(shared_from_this()));
}

void Squirrel::Print() const {
  std::cout << "Squirrel: " << *this << std::endl;
}

void Squirrel::Save(std::ostream& os) const {
  os << 5 << " " << x << " " << y << " " << name << std::endl;
}
