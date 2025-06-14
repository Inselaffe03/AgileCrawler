//
// Created by patrik on 6/6/25.
//
// AStar.cpp
#include "AStarPathfinder.h"
#include <algorithm>
#include <iostream>
#include <list>  // Included from snippet, good for open/closed lists

bool AStarPathfinder::findPath(int startX, int startY, int goalX, int goalY, Room& room)
{
    openList = {};
    closedList.clear();
    path.clear();

    start = Point(startX, startY);
    goal = Point(goalX, goalY);
    currentRoom = &room;

    if (!isValid(start, *currentRoom) || !isValid(goal, *currentRoom))
    {
        std::cout << "Invalid start or goal position for A*" << std::endl;
        return false;
    }

    if (start == goal)
    {
        path.push_back({ static_cast<float>(start.x), static_cast<float>(start.y) });
        return true;
    }

    Node startNode;
    startNode.pos = start;
    startNode.parent = start; // Parent of start is itself
    startNode.g = 0;
    startNode.h = calcHeuristic(start);
    startNode.f = startNode.g + startNode.h;
    openList.push(startNode);

    while (!openList.empty())
    {
        Node current = openList.top();
        openList.pop();

        // If current node's position is already in closedList, it means we've found
        // an optimal path to it already and processed it. Skip.
        if (closedList.count(current.pos))
        {
            continue;
        }

        closedList[current.pos] = current; // Add to closed list (unordered_map insertion)

        if (current.pos == goal)
        {
            reconstructPath();
            return true;
        }

        if (processNeighbors(current, *currentRoom))
        {
            // processNeighbors returns true if it found the goal and added it to closedList
            reconstructPath();
            return true;
        }
    }

    std::cout << "No path found by A*" << std::endl;
    return false;
}

int AStarPathfinder::calcHeuristic(const Point& p)
{
    int dx = std::abs(goal.x - p.x);
    int dy = std::abs(goal.y - p.y);
    return 10 * (dx + dy) - 6 * std::min(dx, dy); // Octile distance
}

bool AStarPathfinder::isValid(const Point& p, Room& room)
{
    if (p.x < 0 || p.x >= ROOM_WIDTH || p.y < 0 || p.y >= ROOM_HEIGHT)
    {
        return false;
    }
    // Tile type 0 is walkable. Accessing room_layout with [y][x]
    return room.room_layout[p.y][p.x] == 0;
}

bool AStarPathfinder::processNeighbors(Node& current, Room& room)
{
    for (int i = 0; i < 8; ++i)
    {
        Point neighborPos = current.pos + neighbors[i];
        int moveCost = (i < 4) ? 10 : 14;

        if (neighborPos == goal)
        {
            Node goalNode;
            goalNode.pos = goal;
            goalNode.parent = current.pos;
            goalNode.g = current.g + moveCost;
            goalNode.h = 0;
            goalNode.f = goalNode.g + goalNode.h;
            closedList[goalNode.pos] = goalNode; // Add goal to closed list
            return true; // Goal found
        }

        if (!isValid(neighborPos, room))
        {
            continue;
        }

        // Check if the neighbor is already in the closed list.
        if (closedList.count(neighborPos))
        {
            continue; // Already processed and in closed list
        }

        int g_new = current.g + moveCost;
        int h_new = calcHeuristic(neighborPos);
        int f_new = g_new + h_new;

        // Standard A* would check if neighbor is in openList and update if new path is better.
        // This implementation relies on the priority queue handling multiple paths and
        // the check in findPath (closedList.count(current.pos)) to discard suboptimal ones
        // once a node is closed. This is simpler if not implementing decrease-key for openList.
        Node neighborNode;
        neighborNode.pos = neighborPos;
        neighborNode.parent = current.pos;
        neighborNode.g = g_new;
        neighborNode.h = h_new;
        neighborNode.f = f_new;
        openList.push(neighborNode);
    }
    return false;
}

void AStarPathfinder::reconstructPath()
{
    path.clear();
    path.resize(50); // Preallocate space for path, size can be adjusted as needed

    auto it_goal = closedList.find(goal);
    if (it_goal == closedList.end())
    {
        std::cout << "Error reconstructing path: Goal node not found in closed list." << std::endl;
        return;
    }
    Node *current_trace = &(it_goal->second);

    std::vector<b2Vec2> tempPath;
    tempPath.resize(50); // Resize to fit the path, can be adjusted as needed
    while (!(current_trace->pos == start))
    {

        tempPath.push_back({ static_cast<float>(current_trace->pos.x), static_cast<float>(current_trace->pos.y) });

        Point parentPos = current_trace->parent;

        // If current node is start and its parent is itself, we've completed tracing.
        // This check handles the case where start node's parent is set to itself.
        if (current_trace->pos == parentPos)
        { // current_trace->pos == start && current_trace->parent == start
            break;
        }

        auto it_parent = closedList.find(parentPos);
        if (it_parent == closedList.end())
        {
            std::cout << "Error reconstructing path: Parent node not found in closed list." << std::endl;
            path.clear();
            return;
        }
        current_trace = &(it_parent->second);
    }


    tempPath.emplace_back(b2Vec2{static_cast<float>(start.x), static_cast<float>(start.y)});
    std::reverse(tempPath.begin(), tempPath.end());
    this->path = tempPath;
}

std::vector<b2Vec2> AStarPathfinder::getPath()
{
    return path;
}

// Compatibility function for existing code
std::vector<b2Vec2> AStarPathfinding(int startX, int startY, int goalX, int goalY, Room& room)
{
    AStarPathfinder pathfinder;
    if (pathfinder.findPath(startX, startY, goalX, goalY, room))
    {
        auto resultPath {pathfinder.getPath()};
        return resultPath;
    }
    else
    {
        std::cout << "Path found with 0 nodes (new A*)" << std::endl;
        static std::vector<b2Vec2> emptyPath; // Return an empty path if no path is found
        return emptyPath;
    }
}
