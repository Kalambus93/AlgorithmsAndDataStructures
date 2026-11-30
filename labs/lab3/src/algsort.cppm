export module algsort;

import std;
import tllist;

/*export void SimpleInclusion(std::vector<int> &vector)
{
}*/

export stats CombSort(std::vector<int> &vector)
{
    stats comb_sort;

    if (vector.empty())
    {
        return comb_sort;
    }

    float coef = 1.25;
    std::size_t interval = vector.size() - 1;

    while (interval >= 1)
    {
        for (int i = 0; i + interval < vector.size(); ++i)
        {
            ++comb_sort.comparison_count;
            if (vector[i] > vector[i + interval])
            {
                int temp = vector[i];
                vector[i] = vector[i + interval];
                vector[i + interval] = temp;
                comb_sort.copy_count += 3;
            }

            else
            {
                continue;
            }
        }

        interval = interval / coef;
    }

    return comb_sort;
}

/*export void NaturalTwoWayMergeSort(std::vector<int> vector)
{
}*/