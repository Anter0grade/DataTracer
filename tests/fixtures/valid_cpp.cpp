namespace example {

class Calculator {
public:
    int calculate(int value) const {
        return value * 2;
    }
};

struct Point {
    int x;
    int y;
};

using Coordinate = int;

enum class Mode { Fast, Safe };

} // namespace example

int main() {
    example::Calculator calc;
    return calc.calculate(21);
}
