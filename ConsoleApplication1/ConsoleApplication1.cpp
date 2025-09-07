
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

#define RD "D:/Graph_lab1/image.ppm"
#define WD "D:/Graph_lab1/new_image.ppm"
using namespace std;

struct RGB {
    unsigned char r, g, b;
};

class Image1
{
public:
    int width, height;
    std::vector<RGB> pixels;

    Image1(const string& filepath) 
    {
        ifstream stream(filepath, ios::binary);
        if (!stream) {
            cout << "невозможно открыть файл"<< endl;
            return;
        }
        stream.ignore(100, '\n');
        stream >> width >> height;
        stream.ignore(100, '\n');
        stream.ignore(100, '\n');

        pixels.resize(width * height);
        stream.read(reinterpret_cast<char*>(pixels.data()), pixels.size() * sizeof(RGB));
    }
    void Replace_Pixel(int x, int y, unsigned char r, unsigned char g, unsigned char b)
    {
        pixels[y*width+x] = { r, g, b };
    }
    bool Save_image(const string& filepath) 
    {
        ofstream stream(filepath, ios::binary);
        if (!stream) {
            cout << "не удалось создать файл" << endl;
            return false;
        }
        stream << "P6\n" << width << " " << height << "\n255\n";
        stream.write(reinterpret_cast<const char*>(pixels.data()), pixels.size() * sizeof(RGB));
        return true;
    }
};
int main()
{
    Image1 image(RD);
    image.Replace_Pixel(0,0,0,0,0);
    image.Replace_Pixel(image.width / 2 + 1, 0, 255, 0, 0);
    image.Replace_Pixel(image.width / 2 + 1, image.height / 2 + 1, 255, 0, 255);
    image.Save_image(WD);
}

