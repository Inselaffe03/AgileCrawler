//
// Created by patrik on 6/6/25.
//

// AStar.h
#ifndef ASTAR_H
#define ASTAR_H

#include <list>
#include <queue>
#include <unordered_map>
#include <vector>
#include "box2d/box2d.h"
#include "../../../Room.h"

class AStarPathfinder
{
public:
    struct Point
    {
        int x, y;

        Point(int a = 0, int b = 0) : x { a }, y { b }
        {
        }

        bool operator==(const Point& o) const { return o.x == x && o.y == y; }
        Point operator+(const Point& o) const { return Point(o.x + x, o.y + y); }
    };

    struct Node
    {
        Point pos, parent;
        int g, h, f;  // g = cost from start, h = heuristic to goal, f = g + h

        Node() : g(0), h(0), f(0)
        {
        }

        bool operator==(const Node& o) const { return pos == o.pos; }
        bool operator==(const Point& o) const { return pos == o; }
        bool operator<(const Node& o) const { return f < o.f; }
    };
    struct CompareNode {
        bool operator()(const Node& a, const Node& b) const {
            return a.f > b.f; // Für Min-Heap (kleinstes f oben)
        }
    };

    struct PointHash {
        std::size_t operator()(const AStarPathfinder::Point& p) const {
            return std::hash<int>()(p.x) ^ (std::hash<int>()(p.y) << 1);
        }
    };

    AStarPathfinder()
    {
    }


    // Find path from start to goal in the given room
    bool findPath(int startX, int startY, int goalX, int goalY, Room& room);

    // Get the resulting path after a successful search
    std::vector<b2Vec2> getPath();

private:
    // Calculate heuristic (Octile distance)
    int calcHeuristic(const Point& p);

    // Check if a point is valid (within bounds and walkable)
    bool isValid(const Point& p, Room& room);

    // Process neighbors of current node
    bool processNeighbors(Node& node, Room& room);

    // Generate path after successful search
    void reconstructPath();

    Point start, goal;
    Room *currentRoom;
    std::priority_queue<Node, std::vector<Node>, CompareNode> openList;
    std::unordered_map<Point, Node, PointHash> closedList;
    std::vector<b2Vec2> path;

    // 8 possible movement directions
    Point neighbors[8] = {
    Point(0, -1),  // Up
    Point(1, 0),   // Right
    Point(0, 1),   // Down
    Point(-1, 0),  // Left
    Point(1, -1),  // Up-Right
    Point(1, 1),   // Down-Right
    Point(-1, 1),  // Down-Left
    Point(-1, -1)  // Up-Left
    };
};

// Function to find path (for compatibility with your existing code)
std::vector<b2Vec2> AStarPathfinding(int startX, int startY, int goalX, int goalY, Room& room);

#endif // ASTAR_H
