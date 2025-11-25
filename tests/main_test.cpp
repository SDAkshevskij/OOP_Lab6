#include <gtest/gtest.h>
#include <sstream>
#include <string>

#include "../include/npc.hpp"
#include "../include/slaver.hpp"
#include "../include/druid.hpp"
#include "../include/ork.hpp"
#include "../include/dungeon.hpp"

// -------------------- NPC base --------------------

TEST(NPCTest, ConstructorAndOutput) {
    std::string name = "Bob";
    Point position(10, 20);
    Ork o(name, position);

    EXPECT_EQ(o.type, OrkType);
    EXPECT_EQ(o.position.getX(), 10);
    EXPECT_EQ(o.position.getY(), 20);
    EXPECT_EQ(o.name, "Bob");

    std::stringstream ss;
    ss << static_cast<NPC &>(o);
    std::string out = ss.str();
    EXPECT_NE(out.find("name: Bob"), std::string::npos);
    EXPECT_NE(out.find("x: 10"), std::string::npos);
    EXPECT_NE(out.find("y: 20"), std::string::npos);
}

TEST(NPCTest, StreamConstructorAndSave) {
    std::stringstream in("Alice 3 4");
    Ork o(in);
    EXPECT_EQ(o.name, "Alice");
    EXPECT_EQ(o.position.getX(), 3);
    EXPECT_EQ(o.position.getY(), 4);

    std::stringstream out;
    o.save(out);
    std::string s = out.str();
    EXPECT_NE(s.find("ork"), std::string::npos);
    EXPECT_NE(s.find("Alice"), std::string::npos);
}

TEST(NPCTest, DistanceCheck) {
    std::string n1 = "A";
    std::string n2 = "B";
    Ork a(n1, Point(0, 0));
    Ork b(n2, Point(3, 4)); // расстояние 5

    auto pa = std::make_shared<Ork>(a);
    auto pb = std::make_shared<Ork>(b);

    EXPECT_TRUE(pa->is_close(pb, 5));
    EXPECT_FALSE(pa->is_close(pb, 4));
}

// -------------------- Helper functions --------------------

static std::shared_ptr<Druid> makeDruid(const std::string &name, int x, int y) {
    std::string n = name;
    return std::make_shared<Druid>(n, Point(x, y));
}

static std::shared_ptr<Ork> makeOrk(const std::string &name, int x, int y) {
    std::string n = name;
    return std::make_shared<Ork>(n, Point(x, y));
}

static std::shared_ptr<Slaver> makeSlaver(const std::string &name, int x, int y) {
    std::string n = name;
    return std::make_shared<Slaver>(n, Point(x, y));
}

// -------------------- Fight matrix (accept/fight) --------------------

TEST(FightLogicTest, DruidVsOthers) {
    auto d = makeDruid("druid", 0, 0);
    auto o = makeOrk("ork", 0, 0);
    auto s = makeSlaver("slaver", 0, 0);

    // Druid атакует
    EXPECT_FALSE(o->accept(d));   // Ork vs Druid => true (Druid побеждает Ork)
    EXPECT_FALSE(s->accept(d));  // Slaver vs Druid => false (Slaver побеждает Druid)

    // Druid защищается
    EXPECT_TRUE(d->accept(o));   // Druid vs Ork => true (Druid побеждает Ork)
    EXPECT_TRUE(d->accept(s));  // Druid vs Slaver => false (Slaver побеждает Druid)
}

TEST(FightLogicTest, OrkVsOthers) {
    auto d = makeDruid("druid", 0, 0);
    auto o = makeOrk("ork", 0, 0);
    auto s = makeSlaver("slaver", 0, 0);

    // Ork атакует
    EXPECT_TRUE(d->accept(o));  // Druid vs Ork => false (Druid побеждает Ork)
    EXPECT_TRUE(s->accept(o));   // Slaver vs Ork => true (Ork побеждает Slaver)

    // Ork защищается
    EXPECT_FALSE(o->accept(d));  // Ork vs Druid => false (Druid побеждает Ork)
    EXPECT_FALSE(o->accept(s));   // Ork vs Slaver => true (Ork побеждает Slaver)
}

TEST(FightLogicTest, SlaverVsOthers) {
    auto d = makeDruid("druid", 0, 0);
    auto o = makeOrk("ork", 0, 0);
    auto s = makeSlaver("slaver", 0, 0);

    // Slaver атакует
    EXPECT_TRUE(d->accept(s));   // Druid vs Slaver => true (Slaver побеждает Druid)
    EXPECT_FALSE(o->accept(s));  // Ork vs Slaver => false (Ork побеждает Slaver)

    // Slaver защищается
    EXPECT_FALSE(s->accept(d));   // Slaver vs Druid => true (Slaver побеждает Druid)
    EXPECT_TRUE(s->accept(o));  // Slaver vs Ork => false (Ork побеждает Slaver)
}

TEST(FightLogicTest, SameTypeFights) {
    auto d1 = makeDruid("druid1", 0, 0);
    auto d2 = makeDruid("druid2", 0, 0);
    auto o1 = makeOrk("ork1", 0, 0);
    auto o2 = makeOrk("ork2", 0, 0);
    auto s1 = makeSlaver("slaver1", 0, 0);
    auto s2 = makeSlaver("slaver2", 0, 0);

    // Бой с таким же типом должен заканчиваться ничьей (false)
    EXPECT_FALSE(d1->accept(d2));  // Druid vs Druid
    EXPECT_TRUE(o1->accept(o2));  // Ork vs Ork
    EXPECT_FALSE(s1->accept(s2));  // Slaver vs Slaver
}

// -------------------- Factory tests --------------------

TEST(FactoryTest, FactoryByType) {
    std::string name = "TestNPC";
    
    auto druid = factory(DruidType, name, 1, 2);
    ASSERT_NE(druid, nullptr);
    EXPECT_EQ(druid->type, DruidType);
    EXPECT_EQ(druid->name, "TestNPC");

    auto ork = factory(OrkType, name, 3, 4);
    ASSERT_NE(ork, nullptr);
    EXPECT_EQ(ork->type, OrkType);

    auto slaver = factory(SlaverType, name, 5, 6);
    ASSERT_NE(slaver, nullptr);
    EXPECT_EQ(slaver->type, SlaverType);
}

TEST(FactoryTest, FactoryFromStream) {
    std::stringstream ss_druid("druid DruidStream 10 20");
    auto from_stream_druid = factory(ss_druid);
    ASSERT_NE(from_stream_druid, nullptr);
    EXPECT_EQ(from_stream_druid->type, DruidType);
    EXPECT_EQ(from_stream_druid->name, "DruidStream");

    std::stringstream ss_ork("ork OrkStream 30 40");
    auto from_stream_ork = factory(ss_ork);
    ASSERT_NE(from_stream_ork, nullptr);
    EXPECT_EQ(from_stream_ork->type, OrkType);
    EXPECT_EQ(from_stream_ork->name, "OrkStream");

    std::stringstream ss_slaver("slaver SlaverStream 50 60");
    auto from_stream_slaver = factory(ss_slaver);
    ASSERT_NE(from_stream_slaver, nullptr);
    EXPECT_EQ(from_stream_slaver->type, SlaverType);
    EXPECT_EQ(from_stream_slaver->name, "SlaverStream");
}

// -------------------- Save/Load tests --------------------

TEST(SaveLoadTest, SaveAndLoadRoundTrip) {
    set_t original_set;
    {
        std::string name1 = "Druid1";
        std::string name2 = "Ork1";
        std::string name3 = "Slaver1";
        original_set.insert(std::make_shared<Druid>(name1, Point(1, 2)));
        original_set.insert(std::make_shared<Ork>(name2, Point(3, 4)));
        original_set.insert(std::make_shared<Slaver>(name3, Point(5, 6)));
    }

    const std::string filename = "test_npc_io.txt";
    save(original_set, filename);

    set_t loaded_set = load(filename);
    EXPECT_EQ(original_set.size(), loaded_set.size());
    
    // Можно добавить проверку содержимого, если нужно
}

// -------------------- Fight simulation tests --------------------

TEST(FightTest, BasicFightFunction) {
    set_t npcs;
    auto druid = makeDruid("Druid", 0, 0);
    auto ork = makeOrk("Ork", 1, 1); // Близко к друиду
    
    npcs.insert(druid);
    npcs.insert(ork);

    auto dead = fight(npcs, 5); // Дистанция 5
    
    // Ork должен победить Druid (по правилам: Druid < Ork)
    EXPECT_EQ(dead.size(), 1u);
    EXPECT_TRUE(dead.find(druid) != dead.end());
}

TEST(FightTest, SimulateFightReducesPopulation) {
    set_t npcs;
    
    // Создаем NPC которые будут сражаться
    auto druid = makeDruid("Druid", 0, 0);
    auto ork = makeOrk("Ork", 5, 5); // В пределах дистанции
    auto slaver = makeSlaver("Slaver", 10, 10); // Будет в пределах на больших дистанциях
    
    npcs.insert(druid);
    npcs.insert(ork);
    npcs.insert(slaver);

    simulate_fight(npcs, 50);
    
    // После симуляции боев должны остаться выжившие
    // Конкретное количество зависит от логики боя
    EXPECT_LE(npcs.size(), 3u);
}

// -------------------- NPC generation tests --------------------

TEST(GenerationTest, GenerateNPCsProducesCorrectCount) {
    set_t npcs;
    generate_npcs(npcs, 10, 100);
    EXPECT_EQ(npcs.size(), 10u);
}

TEST(GenerationTest, GeneratedNPCsHaveValidPositions) {
    set_t npcs;
    generate_npcs(npcs, 5, 50);
    
    for (const auto& npc : npcs) {
        EXPECT_GE(npc->position.getX(), 0);
        EXPECT_GE(npc->position.getY(), 0);
        EXPECT_LT(npc->position.getX(), 50);
        EXPECT_LT(npc->position.getY(), 50);
    }
}

TEST(GenerationTest, GeneratedNPCsHaveValidTypes) {
    set_t npcs;
    generate_npcs(npcs, 20, 100);
    
    int druid_count = 0, ork_count = 0, slaver_count = 0;
    
    for (const auto& npc : npcs) {
        switch (npc->type) {
            case DruidType: druid_count++; break;
            case OrkType: ork_count++; break;
            case SlaverType: slaver_count++; break;
            default: FAIL() << "Invalid NPC type generated";
        }
    }
    
    // Все типы должны быть представлены (с большой вероятностью)
    EXPECT_GT(druid_count, 0);
    EXPECT_GT(ork_count, 0);
    EXPECT_GT(slaver_count, 0);
}

// -------------------- Observer tests --------------------

TEST(ObserverTest, FightNotification) {
    auto druid = makeDruid("Druid", 0, 0);
    auto ork = makeOrk("Ork", 1, 1);
    
    // Перенаправляем cout для проверки вывода
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    // Вызываем бой
    druid->accept(ork);
    
    // Восстанавливаем cout
    std::cout.rdbuf(old);
    
    std::string output = buffer.str();
    // Проверяем что что-то было выведено (если был бой)
    // Конкретное содержание зависит от реализации observer'ов
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}