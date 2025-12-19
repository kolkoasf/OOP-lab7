#include "pegasus.hpp"

Pegasus::Pegasus(int _x, int _y, const std::string& _name) : NPC(PegasusType, _x, _y, _name) {
}

Pegasus::Pegasus(std::istream& is) : NPC(PegasusType, is) {
}

bool Pegasus::Accept(std::shared_ptr<Visitor> visitor) {
  return visitor->VisitPegasus(std::static_pointer_cast<Pegasus>(shared_from_this()));
}

void Pegasus::Print() const {
  std::cout << "Pegasus: " << *this << std::endl;
}

void Pegasus::Save(std::ostream& os) const {
  os << 6 << " " << x << " " << y << " " << name << std::endl;
}
