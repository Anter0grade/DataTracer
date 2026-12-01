struct Point {
    int x;
    int y;
};

int calculate(int value) {
    int result = value * 2;
    return result;
}

int main(void) {
    struct Point point = {1, 2};
    return calculate(point.x);
}
