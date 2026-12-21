class Vector:
    def __init__(self, data=None, size=0):
        if data:
            self.data = data
        else:
            self.data = [0 for _ in range(size)]

    def __len__(self):
        return len(self.data)

    def __add__(self, other):
        if len(self) != len(other):
            print("dimensional mismatch")
            return -1
        output = Vector(size=len(self))
        for i in range(len(self)):
            output.data[i] = self.data[i] + other.data[i]
        return output


def main():
    v1 = Vector([_ for _ in range(1, 21)])
    v2 = v1
    for i in range(10000000):
        v2 = v2 + v1
    print(v2.data)


if __name__ == "__main__":
    main()
