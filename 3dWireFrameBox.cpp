//Steven Munich
//A simple 3D wireframe sandbox using Win32 API and GDI for rendering.
// Controls:
//  - Press 'A' to toggle the display of XYZ axes(You can not see the Z axes as it is perpendicular to both, staring right at us as a dot in 2D).

// This library works similar to the library in Java for drawing 3D wireframes, but is implemented in C++ using the Win32 API.

// Note: This is a personal project for learning Linear Algebra(already done in Java) and 3D graphics concepts, as well as the Windows library. It is not optimized for performance or advanced graphics features.
// Uses rotation matrices and simple perspective projection for 3D to 2D conversion. Sin and Cos functions from cmath are used for rotation calculations.

#include <windows.h>
#include <vector>
#include <cmath>

#pragma comment(linker, "/SUBSYSTEM:WINDOWS") //Macro that tells linker to build a Windows app, not a console app.

#define WIDTH 800
#define HEIGHT 600

struct Vector3 { // Simple 3D vector class with basic operations
    float x, y, z;
    Vector3 operator+(const Vector3& rhs) const { return { x + rhs.x, y + rhs.y, z + rhs.z }; }
    Vector3 operator-(const Vector3& rhs) const { return { x - rhs.x, y - rhs.y, z - rhs.z }; }
    Vector3 operator*(float s) const { return { x * s, y * s, z * s }; }
};

struct Matrix3x3 { // Simple 3x3 matrix for rotation
    float m[3][3];
    Vector3 apply(const Vector3& v) const {
        return {
            m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z
        };
    }
	static Matrix3x3 rotationY(float angle) { // Rotation around Y-axis
        float c = cos(angle), s = sin(angle);
        return { {{ c, 0, s }, { 0, 1, 0 }, { -s, 0, c }} };
    }
};

struct Object3D { // Simple 3D object with vertices and edges for wireframe
    std::vector<Vector3> vertices;
    std::vector<std::pair<int, int>> edges;

	//apply transformation matrix to all vertices
    void transform(const Matrix3x3& mat) {
        for (auto& v : vertices) v = mat.apply(v);
    }
};

Object3D cube = {
    {
        {-1,-1,-1},{1,-1,-1},{1,1,-1},{-1,1,-1},
		{-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1} // Vertices of a cube
    },
    {
        {0,1},{1,2},{2,3},{3,0},{4,5},{5,6},{6,7},{7,4},
		{0,4},{1,5},{2,6},{3,7} // Edges of the cube
    }
};

POINT project(const Vector3& v) { // Simple perspective projection to 2D screen coordinates.
    float fov = 400, depth = v.z + 5.0f;
    return {
        static_cast<int>(v.x * fov / depth + WIDTH / 2), // X-axis
		static_cast<int>(v.y * fov / depth + HEIGHT / 2) // Y-axis
    };
}

void drawObject(HDC hdc, const Object3D& obj) { // Draw the wireframe object
    for (auto& edge : obj.edges) {
        POINT p1 = project(obj.vertices[edge.first]);
        POINT p2 = project(obj.vertices[edge.second]);
        MoveToEx(hdc, p1.x, p1.y, nullptr);
        LineTo(hdc, p2.x, p2.y);
    }
}

void drawAxes(HDC hdc) { // Draw XYZ axes for reference
    Vector3 origin = { 0,0,0 };
    Vector3 x = { 2,0,0 }, y = { 0,2,0 }, z = { 0,0,2 };
    POINT o = project(origin), px = project(x), py = project(y), pz = project(z);
    MoveToEx(hdc, o.x, o.y, nullptr); LineTo(hdc, px.x, px.y);
    MoveToEx(hdc, o.x, o.y, nullptr); LineTo(hdc, py.x, py.y);
    MoveToEx(hdc, o.x, o.y, nullptr); LineTo(hdc, pz.x, pz.y);
}

bool showAxes = true;
float angle = 0.0f;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) { // Window procedure to handle messages
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hwnd, &ps); // Get device context for drawing
		Object3D temp = cube; // Copy cube to apply transformations
		temp.transform(Matrix3x3::rotationY(angle)); // Rotate cube
		drawObject(hdc, temp); // Draw the cube
        if (showAxes) drawAxes(hdc);
		EndPaint(hwnd, &ps); // End painting
        return 0;
    }
	case WM_KEYDOWN: // Toggle axes display on 'A' key press
        if (wp == 'A') showAxes = !showAxes;
		InvalidateRect(hwnd, nullptr, TRUE); 
        return 0;
    case WM_TIMER:
		angle += 0.03f; // Increment rotation angle (Speed of rotation)
		InvalidateRect(hwnd, nullptr, TRUE); // Request redraw
        return 0;
	case WM_DESTROY: // Handle window destruction
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) { // Entry point for Windows application

	const int timer_Interval = 30; // Timer interval in milliseconds

	// Register the window class
    WNDCLASS wc = { CS_OWNDC, WndProc, 0, 0, hInst, nullptr, LoadCursor(nullptr, IDC_ARROW),
                    (HBRUSH)(COLOR_WINDOW + 1), nullptr, L"WireframeSandbox" };
    RegisterClass(&wc);

    // Create the window
	HWND hwnd = CreateWindow(L"WireframeSandbox", L"3D Wireframe Sandbox", WS_OVERLAPPEDWINDOW, // Window title and style
		CW_USEDEFAULT, CW_USEDEFAULT, WIDTH, HEIGHT, nullptr, nullptr, hInst, nullptr); 
    ShowWindow(hwnd, nCmdShow);

	//First arguent is the window handle, second is the timer ID (can be any integer), third is the interval in milliseconds, fourth is a pointer to a callback function (nullptr means WM_TIMER messages are posted to the window).
	SetTimer(hwnd, 1, timer_Interval, nullptr); 

	MSG msg; // Message loop
    while (GetMessage(&msg, nullptr, 0, 0)) {
		TranslateMessage(&msg); DispatchMessage(&msg); // Standard message loop
    }
    return 0;
}
