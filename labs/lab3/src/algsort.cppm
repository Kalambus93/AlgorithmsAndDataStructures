export module algsort;

import std;
import tllist;

/*export void SimpleInclusion(std::vector<int> &vector)
{
}*/

export void CombSort(std::vector<int> &vector)
{

    if (vector.empty())
    {
        return;
    }

    float coef = 1.25;
    std::size_t interval = vector.size() - 1;

    while (interval >= 1)
    {
        for (int i = 0; i + interval < vector.size(); ++i)
        {
            if (vector[i] > vector[i + interval])
            {
                int temp = vector[i];
                vector[i] = vector[i + interval];
                vector[i + interval] = temp;
            }

            else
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