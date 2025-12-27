#include <gtest/gtest.h>
#include "npc.h"
#include "Bear.h"
#include "Werewolf.h"
#include "Rogue.h"
#include "Factory.h"
#include <sstream>

TEST(NPCTest, FactoryCreatesNPC) {
    NPCFactory factory;
    
    auto bear = factory.create(NPC::Type::Bear, 100, 100, "BearTest");
    ASSERT_NE(bear, nullptr);
    EXPECT_EQ(bear->get_type(), NPC::Type::Bear);
    
    auto werewolf = factory.create(NPC::Type::Werewolf, 200, 200, "WerewolfTest");
    ASSERT_NE(werewolf, nullptr);
    EXPECT_EQ(werewolf->get_type(), NPC::Type::Werewolf);
    
    auto rogue = factory.create(NPC::Type::Rogue, 300, 300, "RogueTest");
    ASSERT_NE(rogue, nullptr);
    EXPECT_EQ(rogue->get_type(), NPC::Type::Rogue);
}

TEST(NPCTest, CoordinatesValidation) {
    NPCFactory factory;
    

    auto valid = factory.create(NPC::Type::Bear, 250, 250, "Valid");
    EXPECT_NE(valid, nullptr);
    
    auto invalid = factory.create(NPC::Type::Bear, 600, 600, "Invalid");
    EXPECT_EQ(invalid, nullptr);
}

TEST(NPCTest, UniqueNames) {
    NPCFactory factory;
    
    auto npc1 = factory.create(NPC::Type::Bear, 100, 100, "SameName");
    EXPECT_NE(npc1, nullptr);
    
    auto npc2 = factory.create(NPC::Type::Werewolf, 200, 200, "SameName");
    EXPECT_EQ(npc2, nullptr); 
}

TEST(NPCTest, DistanceCalculation) {
    auto bear1 = std::make_shared<Bear>(0, 0, "B1");
    auto bear2 = std::make_shared<Bear>(3, 4, "B2");
    
    // Расстояние 
    EXPECT_TRUE(bear1->is_close(bear2, 5));  // В пределах 5
    EXPECT_FALSE(bear1->is_close(bear2, 4)); // За пределами 4
}

// Загрузка из потока
TEST(NPCTest, LoadFromStream) {
    NPCFactory factory;
    std::stringstream ss;
    
    ss << static_cast<int>(NPC::Type::Bear) << " ";
    ss << 150 << " " << 250 << " " << "LoadedBear";
    
    auto loaded = factory.load(ss);
    ASSERT_NE(loaded, nullptr);
    EXPECT_EQ(loaded->get_x(), 150);
    EXPECT_EQ(loaded->get_y(), 250);
    EXPECT_EQ(loaded->get_name(), "LoadedBear");
}

//Observer выводит сообщения
TEST(NPCTest, ObserverPattern) {
    testing::internal::CaptureStdout();
    
    auto observer = std::make_shared<ConsoleObserver>();
    auto attacker = std::make_shared<Bear>(0, 0, "A");
    auto defender = std::make_shared<Werewolf>(0, 0, "D");
    
    observer->on_fight(attacker, defender, true);
    
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("убил") != std::string::npos);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}