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

    if (vector.size() < 2)
    {
        return comb_sort;
    }

    float coef = 1.25;
    std::size_t interval = vector.size() - 1;
    bool swapped = true;

    while (interval >= 1 || swapped)
    {
        if (interval < 1)
        {
            interval = 1;
        }

        swapped = false;

        for (std::size_t i = 0; i + interval < vector.size(); ++i)
        {
            ++comb_sort.comparison_count;
            if (vector[i] > vector[i + interval])
            {
                int temp = vector[i];
                vector[i] = vector[i + interval];
                vector[i + interval] = temp;
                comb_sort.copy_count += 3;

                swapped = true;
            }
        }

        interval = interval / coef;
    }

    return comb_sort;
}

bool Sorted(const std::vector<int> &vec, stats &s)
{
    if (vec.size() <= 1)
        return true;
    for (std::size_t i = 0; i < vec.size() - 1; ++i)
    {
        s.comparison_count++;
        if (vec[i] > vec[i + 1])
        {
            return false;
        }
    }
    return true;
}

export stats NaturalTwoWayMergeSort(std::vector<int> &vector)
{
    stats ntws;

    int n = vector.size();
    if (n <= 1)
        return ntws;

    std::vector<int> temp(n);

    while (!Sorted(vector, ntws))
    {
        int left = 0;
        int right = n - 1;

        int write_left = 0;
        int write_right = n - 1;
        bool flag_lr = true;

        while (left <= right)
        {
            int left_start = left;
            while (left < right)
            {
                ntws.comparison_count++;
                if (vector[left] <= vector[left + 1])
                {
                    left++;
                }
                else
                {
                    break;
                }
            }
            int left_end = left;
            left++;

            if (left > right)
            {
                if (flag_lr)
                {
                    for (int i = left_start; i <= left_end; ++i)
                    {
                        temp[write_left++] = vector[i];
                        ntws.copy_count++;
                    }
                }
                else
                {
                    for (int i = left_end; i >= left_start; --i)
                    {
                        temp[write_right--] = vector[i];
                        ntws.copy_count++;
                    }
                }
                break;
            }

            int right_end = right;
            while (right > left)
            {
                ntws.comparison_count++;
                if (vector[right] >= vector[right - 1])
                {
                    right--;
                }
                else
                {
                    break;
                }
            }
            int right_start = right;
            right--;

            if (flag_lr)
            {
                int i = left_start;
                int j = right_start;
                while (i <= left_end && j <= right_end)
                {
                    ntws.comparison_count++;
                    if (vector[i] <= vector[j])
                    {
                        temp[write_left++] = vector[i++];
                        ntws.copy_count++;
                    }
                    else
                    {
                        temp[write_left++] = vector[j++];
                        ntws.copy_count++;
                    }
                }
                while (i <= left_end)
                {
                    temp[write_left++] = vector[i++];
                    ntws.copy_count++;
                }
                while (j <= right_end)
                {
                    temp[write_left++] = vector[j++];
                    ntws.copy_count++;
                }
            }
            else
            {
                int i = left_end;
                int j = right_end;

                while (i >= left_start && j >= right_start)
                {
                    ntws.comparison_count++;
                    if (vector[i] >= vector[j])
                    {
                        temp[write_right--] = vector[i--];
                        ntws.copy_count++;
                    }
                    else
                    {
                        temp[write_right--] = vector[j--];
                        ntws.copy_count++;
                    }
                }
                while (i >= left_start)
                {
                    temp[write_right--] = vector[i--];
                    ntws.copy_count++;
                }
                while (j >= right_start)
                {
                    temp[write_right--] = vector[j--];
                    ntws.copy_count++;
                }
            }

            flag_lr = !flag_lr;
        }

        vector.swap(temp);
    }

    return ntws;
}