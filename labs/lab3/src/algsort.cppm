export module algsort;

import std;
import tllist;

/*export void SimpleInclusion(std::vector<int> &vector)
{
}*/

export void CombSort(std::vector<int> &vector)
{
    float coef = 1.25;
    std::size_t interval = vector.size();

    int *end = &vector[interval - 1];

    int *pair_one = nullptr;
    int *pair_two = nullptr;

    while (interval >= 1)
    {
        for (int i = 0; i + interval - 1 < vector.size(); ++i)
        {
            pair_one = &vector[i];
            pair_two = &vector[i + interval - 1];

            if (*pair_one > *pair_two)
            {
                int temp = *pair_one;
                *pair_one = *pair_two;
                *pair_two = temp;
            }

            else if (*pair_one == *pair_two || *pair_one < *pair_two)
            {
                continue;
            }
        }

        interval = interval / coef;
    }
}

/*export void NaturalTwoWayMergeSort(std::vector<int> vector)
{
}*/