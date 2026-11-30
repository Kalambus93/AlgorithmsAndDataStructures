export module algsort;

import std;
import tllist;

export stats SimpleInclusion(std::vector<int> &vector)
{
    stats simple_inclusion;

    if (vector.empty())
    {
        return simple_inclusion;
    }

    TwoLinkedLists<int> list;
    for (std::size_t i = 0; i < vector.size(); ++i)
    {
        list.push_tail(vector[i]);
    }

    for (int i = 1; i < list.GetSize(); ++i)
    {
        int key = list[i];
        int j = i - 1;

        while (j >= 0)
        {
            simple_inclusion.comparison_count++;

            if (list[j] > key)
            {
                list[j + 1] = list[j];
                simple_inclusion.copy_count++;
                j--;
            }
            else
            {
                break;
            }
        }

        list[j + 1] = key;
        simple_inclusion.copy_count++;
    }

    for (int i = 0; i < list.GetSize(); ++i)
    {
        vector[i] = list[i];
    }

    return simple_inclusion;
}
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