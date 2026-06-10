#include <cmath>
#include <iostream>
#include <vector>
#include <string>
#include <thread>   
#include <chrono>   

class CubeRenderer {
  public:
    CubeRenderer(int w = 80, int h = 24) 
      : width(w), height(h),
      zBuffer(width * height, 0),
      buffer(width * height, ' '), 
      A(0), B(0), C(0),       cubeWidth(20),
      distanceFromCam(100),
      zoomlevel(30) {} 
    void run() {
      clearScreen(); 
      hideCursor(); 


      while (true) {
        std::fill(buffer.begin(), buffer.end(), ' ');
        std::fill(zBuffer.begin(), zBuffer.end(), 0);

        renderCube();

        display();
        rotate();

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
      }
    }


  private:
    int width, height;

    std::vector<float> zBuffer; 
    std::vector<char> buffer; 

    float A, B, C;
    float cubeWidth;
    int distanceFromCam;
    float zoomlevel;

    void clearScreen() { 
#ifdef _WIN32
      system("cls");
#else
      system("clear");
#endif
    }

    void hideCursor() { 
      std::cout << "\x1b[?25l";    }




    float calculateX(float i, float j, float k) {
      return i * cos(C) * cos(B) + j * cos(C) * sin(B) * sin(A)  - j * sin(C) * cos(A) 
        + k * cos(C) * sin(B) * cos(A) + k * sin(C) * sin(A);
    }

    float calculateY(float i, float j, float k) {
      return i * sin(C) * cos(B) + j * sin(C) * sin(B) * sin(A) + j * cos(C) * cos(A)
        + k * sin(C) * sin(B) * cos(A) - k * cos(C) * sin(A);
    }

    float calculateZ(float i, float j, float k) {
      return i * -(sin(B)) + j * cos(B) * sin(A) + k * cos(B) * cos(A);
    }

    void renderCube() {
      float increment = 0.8; 

      char chars[] = {'@', '$', '%', '.', '=', '^'}; 
      for (float x = -cubeWidth; x < cubeWidth; x += increment) {
        for (float y = -cubeWidth; y < cubeWidth; y += increment) {
          drawPoint(x, y, -cubeWidth, chars[0]);
          drawPoint(cubeWidth, y, x, chars[1]);
          drawPoint(-cubeWidth, y, -x, chars[2]);
          drawPoint(-x, y, cubeWidth, chars[3]);
          drawPoint(x, -cubeWidth, -y, chars[4]);
          drawPoint(x, cubeWidth, y, chars[5]);
        }
      }
    }

    void drawPoint(float x, float y, float z, char character) {
      float xp = calculateX(x, y, z);
      float yp = calculateY(x, y, z);
      float zp = calculateZ(x, y, z) + distanceFromCam;

      if (zp <= 0) return; 

      float oneoverz = 1 / zp; 
      int screenx = static_cast<int>(width / 2 + zoomlevel * oneoverz * xp * 2);
      int screeny = static_cast<int>(height / 2 + zoomlevel * oneoverz * yp); 


      if (screenx < 0 || screenx >= width || screeny < 0 || screeny >= height) return;

      int index = screeny * width + screenx; 

      if (oneoverz > zBuffer[index]) { 
        zBuffer[index] = oneoverz; 
        buffer[index] = character; 
      }
    }

    void display() {
      std::string frame;
      frame.reserve(width * height + height); 


      frame = "\x1b[H";

      for (int y = 0; y < height; y++) {
        frame.append(&buffer[y * width], width); 

        frame.push_back('\n');
      }

      std::cout << frame << std::flush; 
    }

    void rotate() { 
      A += 0.05;
      B += 0.05;
      C += 0.01;
    }
};

int main() { 

  CubeRenderer cube;
  cube.run();

  return 0;

}
