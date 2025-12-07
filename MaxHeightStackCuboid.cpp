#include <bits/stdc++.h>
using namespace std;

class Box
{
public:
    int length;
    int width;
    int height;
};

// DP array
int dp[303];

int findMaxHeight(vector<Box> &boxes, int bottom_box_index, int index)
{
    // base case
    if (index < 0)
        return 0;

    if (dp[index] != -1)
        return dp[index];

    int maxHeight = 0;

    // recusre
    for (int i = index; i >= 0; i--)
    {
        // if there is no bottom box
        if (bottom_box_index == -1 || (boxes[i].length < boxes[bottom_box_index].length && boxes[i].width < boxes[bottom_box_index].width))

            maxHeight = max(maxHeight, findMaxHeight(boxes, i, i - 1 + boxes[i].height));
    }
    return dp[index] = maxHeight;
}

int maxStackHeight(int heigth[], int width[], int length[], int types)
{
    // creating a vector of type box class
    vector<Box> boxes;

    // initialize do array with -1
    memset(dp, -1, sizeof(dp));

    Box box;

    // create an array of all rotation of given boxes
    for (int i = 0; i < types; i++)
    {
        // copy original box
        box.height = heigth[i];
        box.length = max(length[i], width[i]);
        box.width = min(length[i], width[i]);

        boxes.push_back(box);

        // first rotation of box
        box.height = width[i];
        box.length = max(length[i], heigth[i]);
        box.width = min(length[i], heigth[i]);

        boxes.push_back(box);

        // second rotation of box
        box.height = length[i];
        box.length = max(length[i], width[i]);
        box.width = min(length[i], width[i]);

        boxes.push_back(box);
    }
    // sort by area in ascending order
    sort(boxes.begin(), boxes.end(), [](Box b1, Box b2)
         { return (b1.length * b1.width) < (b2.length * b2.width); });
    return findMaxHeight(boxes, -1, boxes.size() - 1);
}

int main()
{
    int length[] = {4, 1, 4, 10};
    int width[] = {6, 2, 5, 12};
    int height[] = {7, 3, 6, 32};

    int n = sizeof(length) / sizeof(length[0]);

    printf("the maximum possible height of stack is %d \n",
           maxStackHeight(height, length, width, n));
    return 0;
}