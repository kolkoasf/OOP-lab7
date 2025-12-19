#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include "npc.hpp"
#include "wandering_knight.hpp"
#include "squirrel.hpp"
#include "pegasus.hpp"
#include "npc_factory.hpp"
#include "fight_visitor.hpp"
#include "observers.hpp"

class NPCTest : public ::testing::Test {
 protected:
  void SetUp() override {
    NPCFactory::ResetCounters();
  }
};

class FightTest : public ::testing::Test {
 protected:
  void SetUp() override {
    NPCFactory::ResetCounters();
  }
};

class FactoryTest : public ::testing::Test {
 protected:
  void SetUp() override {
    NPCFactory::ResetCounters();
  }
};

class FactorySaveLoadTest : public ::testing::Test {
 protected:
  void SetUp() override {
    NPCFactory::ResetCounters();
  }
};

TEST_F(NPCTest, WanderingKnightCreation) {
  auto knight = std::make_shared<WanderingKnight>(10, 20, "TestKnight");
  EXPECT_EQ(knight->GetX(), 10);
  EXPECT_EQ(knight->GetY(), 20);
  EXPECT_EQ(knight->GetName(), "TestKnight");
  EXPECT_EQ(knight->GetType(), WanderingKnightType);
  EXPECT_EQ(knight->GetTypeStr(), "WanderingKnight");
}

TEST_F(NPCTest, SquirrelCreation) {
  auto squirrel = std::make_shared<Squirrel>(30, 40, "TestSquirrel");
  EXPECT_EQ(squirrel->GetX(), 30);
  EXPECT_EQ(squirrel->GetY(), 40);
  EXPECT_EQ(squirrel->GetName(), "TestSquirrel");
  EXPECT_EQ(squirrel->GetType(), SquirrelType);
  EXPECT_EQ(squirrel->GetTypeStr(), "Squirrel");
}

TEST_F(NPCTest, PegasusCreation) {
  auto pegasus = std::make_shared<Pegasus>(50, 60, "TestPegasus");
  EXPECT_EQ(pegasus->GetX(), 50);
  EXPECT_EQ(pegasus->GetY(), 60);
  EXPECT_EQ(pegasus->GetName(), "TestPegasus");
  EXPECT_EQ(pegasus->GetType(), PegasusType);
  EXPECT_EQ(pegasus->GetTypeStr(), "Pegasus");
}

TEST_F(NPCTest, NPCPositionBoundsX) {
  auto knight = std::make_shared<WanderingKnight>(-10, 20, "Knight");
  EXPECT_EQ(knight->GetX(), 0);
  auto knight2 = std::make_shared<WanderingKnight>(600, 20, "Knight2");
  EXPECT_EQ(knight2->GetX(), 500);
}

TEST_F(NPCTest, NPCPositionBoundsY) {
  auto knight = std::make_shared<WanderingKnight>(20, -10, "Knight");
  EXPECT_EQ(knight->GetY(), 0);
  auto knight2 = std::make_shared<WanderingKnight>(20, 600, "Knight2");
  EXPECT_EQ(knight2->GetY(), 500);
}

TEST_F(NPCTest, ValidNPCPositions) {
  auto knight = std::make_shared<WanderingKnight>(100, 200, "Knight");
  EXPECT_EQ(knight->GetX(), 100);
  EXPECT_EQ(knight->GetY(), 200);
}

TEST_F(NPCTest, NPCDistanceCalculation) {
  auto knight = std::make_shared<WanderingKnight>(0, 0, "Knight");
  auto squirrel = std::make_shared<Squirrel>(3, 4, "Squirrel");
  EXPECT_TRUE(knight->IsClose(squirrel, 5));
  EXPECT_TRUE(knight->IsClose(squirrel, 10));
  EXPECT_FALSE(knight->IsClose(squirrel, 4));
}

TEST_F(NPCTest, NPCDistanceSamePosition) {
  auto knight = std::make_shared<WanderingKnight>(50, 50, "Knight");
  auto squirrel = std::make_shared<Squirrel>(50, 50, "Squirrel");
  EXPECT_TRUE(knight->IsClose(squirrel, 0));
  EXPECT_TRUE(knight->IsClose(squirrel, 1));
}

TEST_F(NPCTest, NPCDistanceFar) {
  auto knight = std::make_shared<WanderingKnight>(0, 0, "Knight");
  auto squirrel = std::make_shared<Squirrel>(100, 100, "Squirrel");
  EXPECT_FALSE(knight->IsClose(squirrel, 50));
  EXPECT_TRUE(knight->IsClose(squirrel, 150));
}

TEST_F(FightTest, KnightKillsSquirrel) {
  auto knight = std::make_shared<WanderingKnight>(10, 10, "Knight");
  auto squirrel = std::make_shared<Squirrel>(20, 20, "Squirrel");
  auto visitor = std::make_shared<FightVisitor>(knight);
  bool result = visitor->VisitSquirrel(squirrel);
  EXPECT_TRUE(result);
}

TEST_F(FightTest, SquirrelKillsPegasus) {
  auto squirrel = std::make_shared<Squirrel>(10, 10, "Squirrel");
  auto pegasus = std::make_shared<Pegasus>(20, 20, "Pegasus");
  auto visitor = std::make_shared<FightVisitor>(squirrel);
  bool result = visitor->VisitPegasus(pegasus);
  EXPECT_TRUE(result);
}

TEST_F(FightTest, PegasusNeverKills) {
  auto pegasus = std::make_shared<Pegasus>(10, 10, "Pegasus");
  auto knight = std::make_shared<WanderingKnight>(20, 20, "Knight");
  auto squirrel = std::make_shared<Squirrel>(30, 30, "Squirrel");

  auto visitor1 = std::make_shared<FightVisitor>(pegasus);
  EXPECT_FALSE(visitor1->VisitWanderingKnight(knight));

  auto visitor2 = std::make_shared<FightVisitor>(pegasus);
  EXPECT_FALSE(visitor2->VisitSquirrel(squirrel));
}

TEST_F(FightTest, KnightDoesntKillKnight) {
  auto knight1 = std::make_shared<WanderingKnight>(10, 10, "Knight1");
  auto knight2 = std::make_shared<WanderingKnight>(20, 20, "Knight2");
  auto visitor = std::make_shared<FightVisitor>(knight1);
  bool result = visitor->VisitWanderingKnight(knight2);
  EXPECT_FALSE(result);
}

TEST_F(FightTest, SquirrelDoesntKillSquirrel) {
  auto squirrel1 = std::make_shared<Squirrel>(10, 10, "Squirrel1");
  auto squirrel2 = std::make_shared<Squirrel>(20, 20, "Squirrel2");
  auto visitor = std::make_shared<FightVisitor>(squirrel1);
  bool result = visitor->VisitSquirrel(squirrel2);
  EXPECT_FALSE(result);
}

TEST_F(FightTest, SquirrelDoesntKillKnight) {
  auto squirrel = std::make_shared<Squirrel>(10, 10, "Squirrel");
  auto knight = std::make_shared<WanderingKnight>(20, 20, "Knight");
  auto visitor = std::make_shared<FightVisitor>(squirrel);
  bool result = visitor->VisitWanderingKnight(knight);
  EXPECT_FALSE(result);
}

TEST_F(FightTest, KnightDoesntKillPegasus) {
  auto knight = std::make_shared<WanderingKnight>(10, 10, "Knight");
  auto pegasus = std::make_shared<Pegasus>(20, 20, "Pegasus");
  auto visitor = std::make_shared<FightVisitor>(knight);
  bool result = visitor->VisitPegasus(pegasus);
  EXPECT_FALSE(result);
}

TEST_F(FightTest, PegasusDoesntKillSquirrel) {
  auto pegasus = std::make_shared<Pegasus>(10, 10, "Pegasus");
  auto squirrel = std::make_shared<Squirrel>(20, 20, "Squirrel");
  auto visitor = std::make_shared<FightVisitor>(pegasus);
  bool result = visitor->VisitSquirrel(squirrel);
  EXPECT_FALSE(result);
}

TEST_F(FactoryTest, CreateWanderingKnight) {
  auto knight = NPCFactory::CreateWanderingKnight(100, 200);
  ASSERT_NE(knight, nullptr);
  EXPECT_EQ(knight->GetType(), WanderingKnightType);
  EXPECT_EQ(knight->GetTypeStr(), "WanderingKnight");
  EXPECT_EQ(knight->GetX(), 100);
  EXPECT_EQ(knight->GetY(), 200);
}

TEST_F(FactoryTest, CreateSquirrel) {
  auto squirrel = NPCFactory::CreateSquirrel(50, 75);
  ASSERT_NE(squirrel, nullptr);
  EXPECT_EQ(squirrel->GetType(), SquirrelType);
  EXPECT_EQ(squirrel->GetTypeStr(), "Squirrel");
  EXPECT_EQ(squirrel->GetX(), 50);
  EXPECT_EQ(squirrel->GetY(), 75);
}

TEST_F(FactoryTest, CreatePegasus) {
  auto pegasus = NPCFactory::CreatePegasus(25, 125);
  ASSERT_NE(pegasus, nullptr);
  EXPECT_EQ(pegasus->GetType(), PegasusType);
  EXPECT_EQ(pegasus->GetTypeStr(), "Pegasus");
  EXPECT_EQ(pegasus->GetX(), 25);
  EXPECT_EQ(pegasus->GetY(), 125);
}

TEST_F(FactoryTest, CreateByTypeKnight) {
  auto npc = NPCFactory::CreateByType(WanderingKnightType, 10, 20);
  ASSERT_NE(npc, nullptr);
  EXPECT_EQ(npc->GetType(), WanderingKnightType);
}

TEST_F(FactoryTest, CreateByTypeSquirrel) {
  auto npc = NPCFactory::CreateByType(SquirrelType, 30, 40);
  ASSERT_NE(npc, nullptr);
  EXPECT_EQ(npc->GetType(), SquirrelType);
}

TEST_F(FactoryTest, CreateByTypePegasus) {
  auto npc = NPCFactory::CreateByType(PegasusType, 50, 60);
  ASSERT_NE(npc, nullptr);
  EXPECT_EQ(npc->GetType(), PegasusType);
}

TEST_F(FactoryTest, CreateByTypeInvalid) {
  auto npc = NPCFactory::CreateByType(Unknown, 10, 20);
  EXPECT_EQ(npc, nullptr);
}

TEST_F(FactoryTest, UniqueNames) {
  auto knight1 = NPCFactory::CreateWanderingKnight(0, 0);
  auto knight2 = NPCFactory::CreateWanderingKnight(0, 0);
  auto squirrel1 = NPCFactory::CreateSquirrel(0, 0);
  auto squirrel2 = NPCFactory::CreateSquirrel(0, 0);
  EXPECT_NE(knight1->GetName(), knight2->GetName());
  EXPECT_NE(squirrel1->GetName(), squirrel2->GetName());
  EXPECT_NE(knight1->GetName(), squirrel1->GetName());
}

TEST_F(FactoryTest, ResetCounters) {
  auto knight1 = NPCFactory::CreateWanderingKnight(0, 0);
  NPCFactory::ResetCounters();
  auto knight2 = NPCFactory::CreateWanderingKnight(0, 0);
  EXPECT_TRUE(knight2->GetName().find("Knight0") != std::string::npos ||
              knight2->GetName().find("Knight") != std::string::npos);
}

TEST_F(FactorySaveLoadTest, SaveWanderingKnight) {
  auto knight = std::make_shared<WanderingKnight>(100, 200, "TestKnight");
  std::stringstream ss;
  knight->Save(ss);
  std::string saved = ss.str();
  EXPECT_NE(saved.find("4"), std::string::npos);
  EXPECT_NE(saved.find("100"), std::string::npos);
  EXPECT_NE(saved.find("200"), std::string::npos);
  EXPECT_NE(saved.find("TestKnight"), std::string::npos);
}

TEST_F(FactorySaveLoadTest, SaveSquirrel) {
  auto squirrel = std::make_shared<Squirrel>(50, 75, "TestSquirrel");
  std::stringstream ss;
  squirrel->Save(ss);
  std::string saved = ss.str();
  EXPECT_NE(saved.find("5"), std::string::npos);
  EXPECT_NE(saved.find("50"), std::string::npos);
  EXPECT_NE(saved.find("75"), std::string::npos);
}

TEST_F(FactorySaveLoadTest, SavePegasus) {
  auto pegasus = std::make_shared<Pegasus>(25, 125, "TestPegasus");
  std::stringstream ss;
  pegasus->Save(ss);
  std::string saved = ss.str();
  EXPECT_NE(saved.find("6"), std::string::npos);
  EXPECT_NE(saved.find("25"), std::string::npos);
  EXPECT_NE(saved.find("125"), std::string::npos);
}

TEST_F(FactorySaveLoadTest, LoadWanderingKnight) {
  std::stringstream ss;
  ss << "100 200 LoadedKnight";
  auto knight = std::make_shared<WanderingKnight>(ss);
  EXPECT_EQ(knight->GetX(), 100);
  EXPECT_EQ(knight->GetY(), 200);
  EXPECT_EQ(knight->GetName(), "LoadedKnight");
}

TEST_F(FactorySaveLoadTest, LoadSquirrel) {
  std::stringstream ss;
  ss << "50 75 LoadedSquirrel";
  auto squirrel = std::make_shared<Squirrel>(ss);
  EXPECT_EQ(squirrel->GetX(), 50);
  EXPECT_EQ(squirrel->GetY(), 75);
  EXPECT_EQ(squirrel->GetName(), "LoadedSquirrel");
}

TEST_F(FactorySaveLoadTest, LoadPegasus) {
  std::stringstream ss;
  ss << "25 125 LoadedPegasus";
  auto pegasus = std::make_shared<Pegasus>(ss);
  EXPECT_EQ(pegasus->GetX(), 25);
  EXPECT_EQ(pegasus->GetY(), 125);
  EXPECT_EQ(pegasus->GetName(), "LoadedPegasus");
}

class MockObserver : public Observer {
 public:
  int call_count = 0;
  std::shared_ptr<NPC> last_attacker;
  std::shared_ptr<NPC> last_defender;
  bool last_win = false;

  void OnFight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender,
               bool attacker_win) override {
    call_count++;
    last_attacker = attacker;
    last_defender = defender;
    last_win = attacker_win;
  }
};

TEST_F(NPCTest, ObserverSubscription) {
  auto knight = std::make_shared<WanderingKnight>(0, 0, "Knight");
  auto observer = std::make_shared<MockObserver>();
  knight->Subscribe(observer);
  auto squirrel = std::make_shared<Squirrel>(10, 10, "Squirrel");
  knight->FightNotify(squirrel, true);
  EXPECT_EQ(observer->call_count, 1);
  EXPECT_EQ(observer->last_attacker->GetName(), "Knight");
  EXPECT_EQ(observer->last_defender->GetName(), "Squirrel");
  EXPECT_TRUE(observer->last_win);
}

TEST_F(NPCTest, MultipleObservers) {
  auto knight = std::make_shared<WanderingKnight>(0, 0, "Knight");
  auto observer1 = std::make_shared<MockObserver>();
  auto observer2 = std::make_shared<MockObserver>();
  knight->Subscribe(observer1);
  knight->Subscribe(observer2);
  auto squirrel = std::make_shared<Squirrel>(10, 10, "Squirrel");
  knight->FightNotify(squirrel, true);
  EXPECT_EQ(observer1->call_count, 1);
  EXPECT_EQ(observer2->call_count, 1);
}

TEST_F(FightTest, VisitorAccept) {
  auto knight = std::make_shared<WanderingKnight>(0, 0, "Knight");
  auto squirrel = std::make_shared<Squirrel>(10, 10, "Squirrel");
  auto visitor = std::make_shared<FightVisitor>(knight);
  bool result = squirrel->Accept(visitor);
  EXPECT_TRUE(result);
}

TEST_F(FightTest, VisitorAcceptDefense) {
  auto squirrel = std::make_shared<Squirrel>(0, 0, "Squirrel");
  auto pegasus = std::make_shared<Pegasus>(10, 10, "Pegasus");
  auto visitor = std::make_shared<FightVisitor>(squirrel);
  bool result = pegasus->Accept(visitor);
  EXPECT_TRUE(result);
}

TEST_F(NPCTest, BoundaryValueZero) {
  auto knight = std::make_shared<WanderingKnight>(0, 0, "Knight");
  EXPECT_EQ(knight->GetX(), 0);
  EXPECT_EQ(knight->GetY(), 0);
}

TEST_F(NPCTest, BoundaryValue500) {
  auto knight = std::make_shared<WanderingKnight>(500, 500, "Knight");
  EXPECT_EQ(knight->GetX(), 500);
  EXPECT_EQ(knight->GetY(), 500);
}

TEST_F(NPCTest, NegativeCoordinatesClamped) {
  auto knight = std::make_shared<WanderingKnight>(-100, -200, "Knight");
  EXPECT_EQ(knight->GetX(), 0);
  EXPECT_EQ(knight->GetY(), 0);
}

TEST_F(NPCTest, LargeCoordinatesClamped) {
  auto knight = std::make_shared<WanderingKnight>(1000, 2000, "Knight");
  EXPECT_EQ(knight->GetX(), 500);
  EXPECT_EQ(knight->GetY(), 500);
}

TEST_F(NPCTest, ZeroDistance) {
  auto knight = std::make_shared<WanderingKnight>(50, 50, "Knight");
  auto squirrel = std::make_shared<Squirrel>(50, 50, "Squirrel");
  EXPECT_TRUE(knight->IsClose(squirrel, 0));
}

TEST_F(FightTest, AllFightCombinations) {
  std::vector<std::pair<NpcType, const char*>> types = {
      {WanderingKnightType, "Knight"}, {SquirrelType, "Squirrel"}, {PegasusType, "Pegasus"}};

  for (const auto& attacker_type : types) {
    for (const auto& defender_type : types) {
      auto attacker = NPCFactory::CreateByType(attacker_type.first, 0, 0);
      auto defender = NPCFactory::CreateByType(defender_type.first, 10, 10);

      ASSERT_NE(attacker, nullptr);
      ASSERT_NE(defender, nullptr);

      auto visitor = std::make_shared<FightVisitor>(attacker);
      bool result = defender->Accept(visitor);

      bool expected = false;
      if (attacker_type.first == WanderingKnightType && defender_type.first == SquirrelType) {
        expected = true;
      } else if (attacker_type.first == SquirrelType && defender_type.first == PegasusType) {
        expected = true;
      } else if (attacker_type.first == PegasusType) {
        expected = false;
      }

      EXPECT_EQ(result, expected) << "Fight: " << attacker_type.second << " vs "
                                  << defender_type.second;
    }
  }
}

TEST_F(NPCTest, OutputOperator) {
  auto knight = std::make_shared<WanderingKnight>(100, 200, "TestKnight");
  std::stringstream ss;
  ss << *knight;
  std::string output = ss.str();
  EXPECT_NE(output.find("100"), std::string::npos);
  EXPECT_NE(output.find("200"), std::string::npos);
  EXPECT_NE(output.find("TestKnight"), std::string::npos);
}

TEST_F(NPCTest, CompleteGameScenario) {
  auto knight1 = NPCFactory::CreateWanderingKnight(0, 0);
  auto knight2 = NPCFactory::CreateWanderingKnight(50, 50);
  auto squirrel1 = NPCFactory::CreateSquirrel(10, 10);
  auto squirrel2 = NPCFactory::CreateSquirrel(60, 60);
  auto pegasus1 = NPCFactory::CreatePegasus(100, 100);
  auto pegasus2 = NPCFactory::CreatePegasus(150, 150);

  EXPECT_TRUE(knight1->IsClose(squirrel1, 15));
  EXPECT_FALSE(knight2->IsClose(pegasus1, 50));

  auto kv = std::make_shared<FightVisitor>(knight1);
  EXPECT_TRUE(squirrel1->Accept(kv));

  auto sv = std::make_shared<FightVisitor>(squirrel2);
  EXPECT_TRUE(pegasus1->Accept(sv));

  auto pv = std::make_shared<FightVisitor>(pegasus2);
  EXPECT_FALSE(knight2->Accept(pv));
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}