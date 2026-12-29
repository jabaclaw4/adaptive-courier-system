#include <cstdint>
#include <cstdlib>
#include <iostream>

#include "domain/city/Adjacency.hpp"

using namespace acs::domain;
using acs::containers::DynamicArray;

void Check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "Test failed: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void AddRoad(DynamicArray<Road>& roads, std::uint32_t id, std::uint32_t from, std::uint32_t to) {
    auto road = Road::Create(RoadId{id}, IntersectionId{from}, IntersectionId{to}, 100.0, 10.0);
    Check(road.has_value(), "Road creation");
    roads.PushBack(road.value());
}

void TestOutgoingAndIncoming() {
    DynamicArray<Road> roads;
    AddRoad(roads, 0, 2, 0);
    AddRoad(roads, 1, 0, 1);
    AddRoad(roads, 2, 0, 2);
    AddRoad(roads, 3, 0, 1);   // параллельна дороге 1

    const Adjacency outgoing = Adjacency::Build(4, roads, AdjacencyDirection::Outgoing);
    const RoadIdRange fromZero = outgoing.GetRoads(0);

    Check(fromZero.GetSize() == 3, "Vertex 0 has three outgoing roads");
    Check(fromZero[0] == RoadId{1} && fromZero[1] == RoadId{2} && fromZero[2] == RoadId{3},
          "Outgoing roads of vertex 0");
    Check(outgoing.GetRoads(1).IsEmpty(), "Vertex without outgoing roads");
    Check(outgoing.GetRoads(2)[0] == RoadId{0}, "Outgoing road of vertex 2");
    Check(outgoing.GetRoads(3).IsEmpty(), "Isolated vertex");

    const Adjacency incoming = Adjacency::Build(4, roads, AdjacencyDirection::Incoming);

    Check(incoming.GetRoads(0).GetSize() == 1 && incoming.GetRoads(0)[0] == RoadId{0},
          "Incoming road of vertex 0");
    Check(incoming.GetRoads(1).GetSize() == 2, "Parallel incoming roads");
}

void TestEmptyGraph() {
    DynamicArray<Road> roads;
    const Adjacency adjacency = Adjacency::Build(2, roads, AdjacencyDirection::Outgoing);
    Check(adjacency.GetRoads(0).IsEmpty() && adjacency.GetRoads(1).IsEmpty(), "Graph without roads");
}

int main() {
    TestOutgoingAndIncoming();
    TestEmptyGraph();
    std::cout << "All adjacency tests passed\n";
}