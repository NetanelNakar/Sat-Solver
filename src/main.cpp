#include <SFML/Graphics.hpp>
#include "graph.h"
#include <vector>
#include <optional>
#include <fstream>
#include <iostream>
#include <cmath>
#include <algorithm> 
#include <random>
#include <ctime>  

const float NODE_RADIUS = 24.f;

// --- Helper Functions ---

// Centers the origin of an sf::Text object based on its visual bounds.
// This provides more accurate centering than manual adjustments.
void centerText(sf::Text& text) {   
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
}

// Returns the index of the node at a given position, or -1 if no node is there.
int hitNodeIndex(const std::vector<Node>& nodes, const sf::Vector2f& pos) {
    for (int i = 0; i < (int)nodes.size(); ++i) {
        sf::Vector2f p = nodes[i].circle.getPosition();
        float dx = p.x - pos.x;
        float dy = p.y - pos.y;
        if (dx*dx + dy*dy <= NODE_RADIUS*NODE_RADIUS) return i;
    }
    return -1;
}

// Draws all edges to the render window.
void drawEdges(sf::RenderWindow& window, const std::vector<Node>& nodes, const std::vector<Edge>& edges) {
    for (const auto& e : edges) {
        if (e.from < 0 || e.from >= (int)nodes.size()) continue;
        if (e.to < 0 || e.to >= (int)nodes.size()) continue;
        sf::Vertex line[] = {
            sf::Vertex(nodes[e.from].circle.getPosition(), sf::Color::White),
            sf::Vertex(nodes[e.to].circle.getPosition(), sf::Color::White)
        };
        window.draw(line, 2, sf::Lines);
    }
}

// Saves the current graph structure to a file.
void saveGraph(const std::string& filename, const std::vector<Node>& nodes, const std::vector<Edge>& edges) {
    std::ofstream ofs(filename);
    if (!ofs) {
        std::cerr << "Failed to open " << filename << " for writing\n";
        return;
    }
    ofs << nodes.size() << "\n";
    for (const auto& n : nodes) {
        auto p = n.circle.getPosition();
        ofs << n.id << " " << p.x << " " << p.y << "\n";
    }
    ofs << edges.size() << "\n";
    for (const auto& e : edges) {
        ofs << e.from << " " << e.to << "\n";
    }
    std::cout << "Saved graph to " << filename << "\n";
}

// Loads a graph structure from a file.
bool loadGraph(const std::string& filename, std::vector<Node>& nodes, std::vector<Edge>& edges, const sf::Font* font) {
    std::ifstream ifs(filename);
    if (!ifs) {
        std::cerr << "Failed to open " << filename << " for reading\n";
        return false;
    }
    nodes.clear();
    edges.clear();
    int n;
    ifs >> n;
    for (int i = 0; i < n; ++i) {
        int id;
        float x,y;
        ifs >> id >> x >> y;
        Node node;
        node.id = id;
        node.circle.setRadius(NODE_RADIUS);
        node.circle.setOrigin(NODE_RADIUS, NODE_RADIUS);
        node.circle.setPosition({x,y});
        node.circle.setFillColor(sf::Color(100,200,250));
        if (font) {
            node.label.setFont(*font);
            node.label.setString(std::to_string(node.id));
            node.label.setCharacterSize(18);
            centerText(node.label); // Use corrected centering
            node.label.setPosition(node.circle.getPosition());
        }
        nodes.push_back(node);
    }
    int m;
    ifs >> m;
    for (int i = 0; i < m; ++i) {
        Edge e;
        ifs >> e.from >> e.to;
        edges.push_back(e);
    }
    std::cout << "Loaded graph from " << filename << "\n";
    return true;
}

void generateRandomGraph(int numVertices, std::vector<Node>& nodes, std::vector<Edge>& edges, std::vector<int>& nodeColors,
                         const sf::Font* font, sf::Vector2u windowSize) {
    // 1. Clear the existing graph data
    nodes.clear();
    edges.clear();
    nodeColors.clear();

    if (numVertices <= 0) return;

    // 2. Setup for modern random number generation
    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
    std::uniform_int_distribution<int> x_dist(NODE_RADIUS + 10, windowSize.x - NODE_RADIUS - 150); // Keep away from UI
    std::uniform_int_distribution<int> y_dist(NODE_RADIUS + 10, windowSize.y - NODE_RADIUS - 10);
    std::uniform_real_distribution<float> prob_dist(0.0f, 1.0f);

    // 3. Create nodes at random positions
    for (int i = 0; i < numVertices; ++i) {
        Node n;
        n.id = i + 1; // Simple ID assignment
        n.circle.setRadius(NODE_RADIUS);
        n.circle.setOrigin(NODE_RADIUS, NODE_RADIUS);
        n.circle.setPosition(sf::Vector2f(x_dist(rng), y_dist(rng)));
        n.circle.setFillColor(sf::Color(100, 200, 250));
        if (font) {
            n.label.setFont(*font);
            n.label.setString(std::to_string(n.id));
            n.label.setCharacterSize(18);
            centerText(n.label);
            n.label.setPosition(n.circle.getPosition());
        }
        nodes.push_back(n);
    }

    // 4. Create random edges based on a probability
    const float edgeProbability = 0.15f; // 15% chance of an edge between any two nodes
    for (int i = 0; i < numVertices; ++i) {
        for (int j = i + 1; j < numVertices; ++j) {
            if (prob_dist(rng) < edgeProbability) {
                edges.push_back({i, j});
            }
        }
    }
    std::cout << "Generated a random graph with " << numVertices << " vertices and " << edges.size() << " edges.\n";
}

int main() {
    sf::RenderWindow window(sf::VideoMode(1000, 700), "C++ Graph Editor (SFML) [Fixed]");
    window.setFramerateLimit(60);

    std::vector<Node> nodes;
    std::vector<Edge> edges;

    // Font (optional)
    sf::Font font;
    bool fontLoaded = false;
    if (font.loadFromFile("arial.ttf")) {
        fontLoaded = true;
    } else {
        std::cerr << "Warning: arial.ttf not found. Node labels will be disabled.\n";
    }

    int nextId = 1;

    // --- NEW: State variables for the status message ---
    sf::Text statusMessage;
    sf::Clock statusMessageClock;
    bool showStatusMessage = false;
    const float STATUS_MESSAGE_DURATION_SECONDS = 3.0f;

    std::optional<int> selectedForEdge; // Index of node selected for edge creation
    int draggingNode = -1;
    sf::Vector2f dragOffset{0,0};
    bool mouseMovedSincePress = false;

    // --- NEW: State variables for graph coloring ---
    int k_colors = 3; // Default number of colors to try
    std::vector<int> nodeColors; // Stores the color index for each node
    const sf::Color defaultNodeColor = sf::Color(100, 200, 250);

    // --- NEW: Color palette for painting nodes ---
    std::vector<sf::Color> colorPalette = {
        sf::Color::Red, sf::Color::Green, sf::Color::Blue,
        sf::Color::Yellow, sf::Color::Magenta, sf::Color::Cyan,
        sf::Color(255, 165, 0), // Orange
        sf::Color(128, 0, 128)  // Purple
    };

    // --- NEW: State variable for the generator ---
    int numVerticesToGenerate = 10; // Default number of vertices

    // --- NEW: UI Elements for the "Paint" button ---
    sf::RectangleShape paintButton(sf::Vector2f(100, 40));
    paintButton.setPosition(880, 20);
    paintButton.setFillColor(sf::Color(80, 80, 80));
    sf::Text paintButtonText;

    // --- NEW: UI Elements for the "Generate" button ---
    sf::RectangleShape generateButton(sf::Vector2f(100, 40));
    generateButton.setPosition(880, 70); // Positioned below the paint button
    generateButton.setFillColor(sf::Color(80, 80, 80));
    sf::Text generateButtonText;

    if (fontLoaded) {
        paintButtonText.setFont(font);
        paintButtonText.setString("Paint");
        paintButtonText.setCharacterSize(20);
        centerText(paintButtonText);
        paintButtonText.setPosition(paintButton.getPosition() + paintButton.getSize() / 2.f);

        // --- NEW: Setup for generate button text ---
        generateButtonText.setFont(font);
        generateButtonText.setString("Generate");
        generateButtonText.setCharacterSize(20);
        centerText(generateButtonText);
        generateButtonText.setPosition(generateButton.getPosition() + generateButton.getSize() / 2.f);

        // --- NEW: Setup for the status message text ---
        statusMessage.setFont(font);
        statusMessage.setCharacterSize(24);
        statusMessage.setFillColor(sf::Color::Yellow);
        // We will set the string and position later, when it's triggered
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            switch (event.type) {
                case sf::Event::Closed:
                    window.close();
                    break;
                case sf::Event::MouseButtonPressed: {
                    sf::Vector2f mpos(event.mouseButton.x, event.mouseButton.y);
                    if (event.mouseButton.button == sf::Mouse::Left) {

                        // --- NEW: Check if Paint button was clicked ---
                        if (paintButton.getGlobalBounds().contains(mpos)) {
                            if (nodes.empty()) {
                                std::cout << "Graph is empty. Nothing to color.\n";
                                break;
                            }
                            // 1. Convert SFML graph to the 'graph' struct
                            graph g;
                            g.vertices = nodes.size();
                            g.adj.resize(g.vertices);
                            for (const auto& edge : edges) {
                                g.adj[edge.from].push_back(edge.to);
                                g.adj[edge.to].push_back(edge.from); // Assuming undirected graph for coloring
                            }
                            
                            // 2. Call the reduction and solver
                            std::cout << "Attempting to color graph with " << k_colors << " colors...\n";
                            bool success = reduce_graph_to_sat(g, k_colors, nodeColors);

                            cout << "Amount of nodes " << nodes.size() << endl;
                            cout << "Amount of colors assigned " << nodeColors.size() << endl;

                            if(success){
                                for(int i = 0; i < nodeColors.size(); i++){
                                    cout << "Node " << i << " Color " << nodeColors[i] << endl;
                                }

                                // 3. Apply the new colors to the nodes
                                for (size_t i = 0; i < nodes.size(); ++i) {
                                    if (i <= (nodeColors.size() + 1) && nodeColors[i] != -1) {
                                        int color_idx = nodeColors[i];
                                        nodes[i].circle.setFillColor(colorPalette[color_idx % colorPalette.size()]);
                                    } else {
                                        nodes[i].circle.setFillColor(sf::Color::White); // Mark nodes that couldn't be colored
                                        std::cout << "Vertex " << nodes[i].id << " could not be colored.\n";
                                    }
                                }
                            }
                            // --- NEW: Trigger the UI message on failure ---
                            else {
                                statusMessage.setString("No Solution Found!");
                                centerText(statusMessage); // Re-center in case text changes
                                statusMessage.setPosition(window.getSize().x / 2.0f, window.getSize().y / 2.0f);
                                
                                showStatusMessage = true;
                                statusMessageClock.restart(); // Start the timer
                            }
                            break; // Prevent creating a node on top of the button
                        }

                        // --- NEW: Check if Generate button was clicked ---
                        if (generateButton.getGlobalBounds().contains(mpos)) {
                            showStatusMessage = false; 
                            generateRandomGraph(numVerticesToGenerate, nodes, edges, nodeColors, fontLoaded ? &font : nullptr, window.getSize());
                            nextId = numVerticesToGenerate + 1; // Reset the ID counter
                            break; // Prevent creating a node on top of the button
                        }

                        int idx = hitNodeIndex(nodes, mpos);
                        if (idx == -1) {
                            // Create node
                            Node n;
                            n.id = nextId++;
                            n.circle.setRadius(NODE_RADIUS);
                            n.circle.setOrigin(NODE_RADIUS, NODE_RADIUS);
                            n.circle.setPosition(mpos);
                            n.circle.setFillColor(sf::Color(100,200,250));
                            if (fontLoaded) {
                                n.label.setFont(font);
                                n.label.setString(std::to_string(n.id));
                                n.label.setCharacterSize(18);
                                centerText(n.label); // Use corrected centering
                                n.label.setPosition(n.circle.getPosition());
                            }
                            nodes.push_back(n);
                        } else {
                            // Clicked an existing node
                            bool ctrl = sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
                                        sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);
                            if (ctrl) {
                                // Select for edge creation
                                if (!selectedForEdge.has_value()) {
                                    selectedForEdge = idx;
                                    nodes[idx].circle.setFillColor(sf::Color(200,160,60)); // Highlight
                                } else {
                                    if (selectedForEdge.value() != idx) {
                                        // Create edge
                                        edges.push_back(Edge{selectedForEdge.value(), idx});
                                        nodes[selectedForEdge.value()].circle.setFillColor(sf::Color(100,200,250));
                                    } else {
                                        // Clicked the same node -> deselect
                                        nodes[idx].circle.setFillColor(sf::Color(100,200,250));
                                    }
                                    selectedForEdge.reset();
                                }
                            } else {
                                // Start dragging
                                draggingNode = idx;
                                dragOffset = nodes[idx].circle.getPosition() - mpos;
                                mouseMovedSincePress = false;
                            }
                        }
                    } else if (event.mouseButton.button == sf::Mouse::Right) {
                        int idx = hitNodeIndex(nodes, mpos);
                        if (idx != -1) {
                            // --- FIXED NODE DELETION LOGIC ---
                            // 1. Erase all edges connected to the node at index 'idx'
                            edges.erase(std::remove_if(edges.begin(), edges.end(), [idx](const Edge& e) {
                                return e.from == idx || e.to == idx;
                            }), edges.end());

                            // 2. Erase the node itself
                            nodes.erase(nodes.begin() + idx);

                            // 3. Update indices in remaining edges for nodes that came after the deleted one
                            for (auto& e : edges) {
                                if (e.from > idx) e.from--;
                                if (e.to > idx) e.to--;
                            }
                        }
                    }
                    break;
                }
                case sf::Event::MouseButtonReleased: {
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        draggingNode = -1; // Stop dragging regardless of movement
                    }
                    break;
                }
                case sf::Event::MouseMoved: {
                    if (draggingNode != -1) {
                        mouseMovedSincePress = true;
                        sf::Vector2f mpos(event.mouseMove.x, event.mouseMove.y);
                        nodes[draggingNode].circle.setPosition(mpos + dragOffset);
                        if (fontLoaded) {
                            nodes[draggingNode].label.setPosition(nodes[draggingNode].circle.getPosition());
                        }
                    }
                    break;
                }
                case sf::Event::KeyPressed: {
                    if (event.key.code == sf::Keyboard::Up) {
                        k_colors++;
                    } else if (event.key.code == sf::Keyboard::Down) {
                        if (k_colors > 1) k_colors--;
                    }
                    else if (event.key.code == sf::Keyboard::Right) {
                        numVerticesToGenerate++;
                    } else if (event.key.code == sf::Keyboard::Left) {
                        if (numVerticesToGenerate > 1) numVerticesToGenerate--;
                    }
                    if (event.key.code == sf::Keyboard::S) {
                        saveGraph("graph.txt", nodes, edges);
                    } else if (event.key.code == sf::Keyboard::L) {
                        // Clear selection before loading
                        if (selectedForEdge.has_value()) {
                            nodes[selectedForEdge.value()].circle.setFillColor(sf::Color(100,200,250));
                            selectedForEdge.reset();
                        }
                        if (loadGraph("graph.txt", nodes, edges, fontLoaded ? &font : nullptr)) {
                            int maxid = 0;
                            for (auto &n : nodes) if (n.id > maxid) maxid = n.id;
                            nextId = maxid + 1;
                        }
                    }
                    break;
                }
                default:
                    break;
            }
        }

        window.clear(sf::Color(30,30,30));
        drawEdges(window, nodes, edges);

        // --- IMPROVEMENT: Draw line preview for new edge ---
        if (selectedForEdge.has_value()) {
            sf::Vector2f startPos = nodes[selectedForEdge.value()].circle.getPosition();
            sf::Vector2f endPos = (sf::Vector2f)sf::Mouse::getPosition(window);
            sf::Vertex line[] = {
                sf::Vertex(startPos, sf::Color::White),
                sf::Vertex(endPos, sf::Color(200, 200, 200, 150)) // Semi-transparent
            };
            window.draw(line, 2, sf::Lines);
        }

        for (const auto& n : nodes) {
            window.draw(n.circle);
            if (fontLoaded) window.draw(n.label);
        }

        if (fontLoaded) {
            // Draw Paint Button
            window.draw(paintButton);
            window.draw(paintButtonText);

            window.draw(generateButton);      
            window.draw(generateButtonText); 

            // Draw HUD Text
            sf::Text hud;
            hud.setFont(font);
            hud.setCharacterSize(16);
            hud.setFillColor(sf::Color::White);
            
            // Update HUD to show instructions for coloring
            std::string hudString = "Left click: create/drag. Ctrl+Click: create edge.\n";
            hudString += "Right click: delete node. S: save | L: load\n";
            hudString += "UP/DOWN: change k | LEFT/RIGHT: change vertex count";
            hud.setString(hudString);
            hud.setPosition(8.f, 8.f);
            window.draw(hud);

            // Draw current K value
            sf::Text k_text;
            k_text.setFont(font);
            k_text.setString("k = " + std::to_string(k_colors));
            k_text.setCharacterSize(20);
            k_text.setPosition(880, 120);
            window.draw(k_text);

            // --- NEW: Draw vertex count text ---
            sf::Text vertex_count_text;
            vertex_count_text.setFont(font);
            vertex_count_text.setString("V = " + std::to_string(numVerticesToGenerate));
            vertex_count_text.setCharacterSize(20);
            vertex_count_text.setPosition(880, 150);
            window.draw(vertex_count_text);
        }
        if (showStatusMessage) {
            // Check if the message's time has expired
            if (statusMessageClock.getElapsedTime().asSeconds() < STATUS_MESSAGE_DURATION_SECONDS) {
                window.draw(statusMessage);
            } else {
                showStatusMessage = false; // Deactivate the message
            }
        }

        window.display();
    }

    return 0;
}