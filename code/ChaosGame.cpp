// CISP 400 - Chaos Game Project
// Author: Brian Mubiru
// Partner: Umar Abdusamadov
// Include important C++ libraries here

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>


//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

int main()
{
	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);
	
	vector<Vector2f> vertices;
	vector<Vector2f> points;
	
	int vertexCount = 3;
	int previousVertex = -1; 
	
	float ratios[] = {
	    0.5f, 0.5f, 0.618f, 0.667f,
	    0.692f, 0.707f, 0.742f, 0.764f
	}; 
	// Load the font for the instructions
	Font font;

	if (!font.loadFromFile("assets/DejaVuSans.ttf"))
	{
	    cout << "Error loading font" << endl;
	    return 1;
	}

	// Set up the instruction text
	Text instructions;
	instructions.setFont(font);
	instructions.setCharacterSize(30);
	instructions.setFillColor(Color::White);
	instructions.setPosition(20, 20);
	while (window.isOpen())
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
		    if (event.type == Event::Closed)
		    {
					// Quit the game when the window is closed
					window.close();
		    }
		    if (event.type == Event::KeyPressed)
		    {
		    	int selectedCount = vertexCount;
		    	
		    	if (event.key.code >= Keyboard::Num3 && event.key.code <= Keyboard::Num9)
		    	{
		    		selectedCount = event.key.code - Keyboard::Num0;
		    	}
		    	else if (event.key.code == Keyboard::Num0)
		    	{
		    		selectedCount = 10;
		    	}
		    	if (selectedCount != vertexCount)
		    	{
		    		vertexCount = selectedCount;
		    		vertices.clear();
		    		points.clear();
		    		previousVertex = -1;
		    	}
		    }
		    if (event.type == sf::Event::MouseButtonPressed)
		    {
			if (event.mouseButton.button == sf::Mouse::Left)
			{
			    std::cout << "the left button was pressed" << std::endl;
			    std::cout << "mouse x: " << event.mouseButton.x << std::endl;
			    std::cout << "mouse y: " << event.mouseButton.y << std::endl;
	
			    if(vertices.size() < vertexCount)
			    {
				vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
			    }
			    else if(points.size() == 0)
			    {
			      // Store the starting point from the fourth click
   			      points.push_back(Vector2f(event.mouseButton.x,
                              				event.mouseButton.y));

			    }
			}
		    }
		}
		// Update instructions based on the user's progress
		if (vertices.size() < vertexCount)
		{
		    instructions.setString("Click to place vertex " +
			to_string(vertices.size() + 1) + " of " + to_string(vertexCount) + " (Press 3-9 or 0 to change polygon)");
		}
		else if (points.empty())
		{
		    instructions.setString("Click anywhere to set the starting point");
		}
		else
		{
		    instructions.setString("Generating fractal... Press R to Reset");
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		// Reset the game when R is pressed
		if (Keyboard::isKeyPressed(Keyboard::R))
		{
		    vertices.clear();
		    points.clear();
			previousVertex = -1;
		}
		/*
		****************************************
		Update
		****************************************
		*/
	
		
if (!points.empty() && vertices.size() == vertexCount &&
    points.size() < 50000)
{
    float ratio = ratios[vertexCount - 3];

    for (int i = 0; i < 200 && points.size() < 50000; i++)
    {
        int randomVertex;

        do
        {
            randomVertex = rand() % vertexCount;
        }
        while (vertexCount >= 4 && randomVertex == previousVertex);

        previousVertex = randomVertex;

        Vector2f lastPoint = points.back();
        Vector2f vertex = vertices[randomVertex];

        Vector2f newPoint(
            lastPoint.x + (vertex.x - lastPoint.x) * ratio,
            lastPoint.y + (vertex.y - lastPoint.y) * ratio
        );

        points.push_back(newPoint);
    }
}

	
		/*
		****************************************
		Draw
		****************************************
		*/
		window.clear();
		for(int i = 0; i < vertices.size(); i++)
		{
		    RectangleShape rect(Vector2f(10,10));
		    rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
		    rect.setFillColor(Color::Blue);
		    window.draw(rect);
		}
		// Display the starting point
		if (!points.empty())
		{
		    CircleShape startingPoint(3);
		    startingPoint.setPosition(points[0]);
		    startingPoint.setFillColor(Color::Red);
		    window.draw(startingPoint);
		}
		RectangleShape pixel(Vector2f(1, 1));
		pixel.setFillColor(Color::White);
		
		for (int i = 1; i < points.size(); i++)
		{
			pixel.setPosition(points[i]);
			window.draw(pixel);
		}
		window.draw(instructions);
		window.display();
	}
}
