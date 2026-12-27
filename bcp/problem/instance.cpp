/*
This file is part of BCP2-MAPF. BCP2-MAPF is licensed under the PolyForm
Noncommercial License 1.0.0. A copy of this license can found in LICENSE.md.

Author: Edward Lam <ed@ed-lam.com>
*/

// #define PRINT_DEBUG

#include "problem/instance.h"
#include "types/debug.h"
#include <cmath>
#include <fstream>
#include <regex>
#include <sstream>

static Node make_agent_node(const Map3D& map, Position x, Position y, Position z = 0, UInt8 orientation = 0)
{
    // Add padding.
    return Node{map.get_n(x + 1, y + 1, z + 1), orientation};
}

Instance::Instance(const FilePath& scenario_path_, const Agent agent_limit_) :
    name(scenario_path_.filename().stem().string()),
    scenario_path(scenario_path_),
    map_path(),
    map(),
    agents()
{
    // Open scenario file.
    std::ifstream scenario_file;
    scenario_file.open(scenario_path, std::ios::in);
    ASSERT(scenario_file.good(), "Cannot find scenario file \"{}\"", scenario_path.string());

    // Read file.
    char buffer[1024];
    scenario_file.getline(buffer, 1024);
    ASSERT(strstr(buffer, "version 1"), "Expecting \"version 1\" scenario file format");

    // Read agents data.
    const auto agent_limit = agent_limit_ < 0 ? std::numeric_limits<Agent>::max() : agent_limit_;
    String agent_map_path;
    Position agent_map_width;
    Position agent_map_height;
    Position start_x;
    Position start_y;
    Position start_z = 0;
    UInt8 start_orientation = 0;
    Position target_x;
    Position target_y;
    Position target_z = 0;
    UInt8 target_orientation = 0;
    Real64 tmp;
    String first_agent_map_path;
    while (num_agents() < agent_limit && scenario_file >> tmp >> agent_map_path >>
                                             agent_map_width >> agent_map_height >> start_x >>
                                             start_y >> target_x >> target_y >> tmp)
    {
        // Add padding.
        agent_map_width += 2;
        agent_map_height += 2;
        // start_x++;
        // start_y++;
        // start_z++;
        // target_x++;
        // target_y++;
        // target_z++;

        // Read map.
        if (map.empty())
        {
            // Prepend the directory of the scenario file.
            map_path = scenario_path.parent_path().append(agent_map_path);

            // Store map data for checking.
            first_agent_map_path = agent_map_path;

            // Read map.
            map = Map3D(map_path);
        }

        // Store the agent.
        const auto a = num_agents();
        auto& [start, target] = agents.emplace_back();
        // start = Node{map.get_n(start_x, start_y, start_z), 0};
        // target = Node{map.get_n(target_x, target_y, target_z), 0};
        start = make_agent_node(map, start_x, start_y, start_z, start_orientation);
        target = make_agent_node(map, target_x, target_y, target_z, target_orientation);
        ASSERT(agent_map_path == first_agent_map_path, "Agent {} uses a different map", a);
        const auto [x, y, z] = map.get_xyz(start.n);

        PRINTLN("Agent {}", a);
        PRINTLN("Stored coordinates ({}, {}, {})", x, y, z);
        PRINTLN("Node ID {}", start.n);
        PRINTLN("Map size {}", map.size());
        PRINTLN("Map width {}", map.width());
        PRINTLN("Map height {}", map.height());
        PRINTLN("Map elevation {}", map.elevation());

        if (start.n >= 0 && start.n < map.size())
        {
            PRINTLN("Passable {}", map[start]);
        }
        ASSERT(agent_map_width == map.width(),
               "Map width of agent {} does not match actual map size",
               a);
        ASSERT(agent_map_height == map.height(),
               "Map height of agent {} does not match actual map size",
               a);
        PRINTLN("Agent {} start ({}, {}, {}) target ({}, {}, {})",
                a, start_x, start_y, start_z,
                target_x, target_y, target_z);
        ASSERT(start.n < map.size() && map[start], "Agent {} starts at an obstacle", a);
        ASSERT(target.n < map.size() && map[target], "Agent {} ends at an obstacle", a);
    }
    ASSERT(agent_limit_ == -1 || num_agents() == agent_limit_,
           "Cannot read {} agents from a scenario with only {} agents",
           agent_limit_,
           num_agents());

    // Close file.
    scenario_file.close();
}
