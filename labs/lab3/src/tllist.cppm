export module tllist;

import std;

export struct stats
{
    std::size_t comparison_count = 0;
    std::size_t copy_count = 0;
};

export int Randomizer(int a, int b)
{
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dis(a, b);
    return dis(gen);
}

export float Randomizer(float a, float b)
{
    static std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<float> dis(a, b);
    return dis(gen);
}

export double Randomizer(double a, double b)
{
    static std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dis(a, b);
    return dis(gen);
}

export std::vector<int> generateRandom(int size)
{
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, 32767);
    std::vector<int> vec(size);
    for (int i = 0; i < size; ++i)
    {
        vec[i] = dist(gen);
    }
    return vec;
}

export std::vector<int> generateSorted(int size)
{
    std::vector<int> vec(size);
    for (int i = 0; i < size; ++i)
    {
        vec[i] = i;
    }
    return vec;
}

export std::vector<int> generateReverseSorted(int size)
{
    std::vector<int> vec(size);
    for (int i = 0; i < size; ++i)
    {
        vec[i] = size - i;
    }
    return vec;
}

export template <typename T>
class TwoLinkedLists
{
private:
    struct Node
    {
        T _info;
        Node *_prev;
        Node *_next;

        Node() : _info(), _prev(nullptr), _next(nullptr) {}
        Node(T info) : _info(info), _prev(nullptr), _next(nullptr) {}
    };

    Node *_head;
    int _size;

public:
    TwoLinkedLists() : _head(nullptr), _size(0) {}

    TwoLinkedLists(int count) : _head(nullptr), _size(0)
    {
        if constexpr (std::is_same_v<T, int> || std::is_same_v<T, float> || std::is_same_v<T, double>)
        {
            for (int i = 0; i < count; ++i)
            {
                T random_info = Randomizer(T(0), T(1000));
                this->push_tail(random_info);
            }
        }

        else if constexpr (std::is_same_v<T, std::string>)
        {
            std::string names[] = {
                "Smith", "Johnson", "Williams", "Brown", "Jones",
                "Garcia", "Miller", "Davis", "Rodriguez", "Martinez",
                "Hernandez", "Lopez", "Gonzalez", "Wilson", "Anderson",
                "Thomas", "Taylor", "Moore", "Jackson", "Martin",
                "Lee", "Perez", "Thompson", "White", "Harris",
                "Sanchez", "Clark", "Ramirez", "Lewis", "Robinson",
                "Walker", "Young", "Allen", "King", "Wright",
                "Scott", "Torres", "Nguyen", "Hill", "Flores",
                "Green", "Adams", "Nelson", "Baker", "Hall",
                "Rivera", "Campbell", "Mitchell", "Carter", "Roberts",
                "Gomez", "Phillips", "Evans", "Turner", "Diaz",
                "Parker", "Cruz", "Edwards", "Collins", "Reyes"};

            for (int i = 0; i < count; ++i)
            {
                int names_count = sizeof(names) / sizeof(names[0]);
                int random_index = Randomizer(0, names_count - 1);

                this->push_tail(names[random_index]);
            }
        }

        else
        {
            throw std::logic_error("You can't randomly generate this type");
        }
    }

    TwoLinkedLists(const TwoLinkedLists &other) : _head(nullptr), _size(0)
    {
        this->push_tail(other);
    }

    TwoLinkedLists(TwoLinkedLists &&other) noexcept : _head(other._head), _size(other._size)
    {
        other._head = nullptr;
        other._size = 0;
    }

    ~TwoLinkedLists()
    {
        while (_head)
        {
            this->pop_head();
        }
    }

    TwoLinkedLists &operator=(const TwoLinkedLists &other)
    {
        if (this != &other)
        {
            while (_head)
            {
                this->pop_head();
            }

            push_tail(other);
        }

        return *this;
    }

    TwoLinkedLists &operator=(TwoLinkedLists &&other) noexcept
    {
        if (this != &other)
        {
            while (_head)
            {
                this->pop_head();
            }

            _head = other._head;
            _size = other._size;

            other._head = nullptr;
            other._size = 0;
        }

        return *this;
    }

    void push_tail(const T &el)
    {
        Node *new_node = new Node(el);

        if (_head == nullptr)
        {
            _head = new_node;
        }

        else
        {
            Node *current = _head;
            while (current->_next)
            {
                current = current->_next;
            }

            new_node->_prev = current;

            current->_next = new_node;
        }

        ++_size;
    }

    void push_tail(const TwoLinkedLists &list)
    {
        for (int i = 0; i < list.GetSize(); ++i)
        {
            this->push_tail(list[i]);
        }
    }

    void push_head(const T &el)
    {
        Node *new_node = new Node(el);

        if (_head == nullptr)
        {
            _head = new_node;
        }
        else
        {
            new_node->_next = _head;
            new_node->_prev = nullptr;

            _head->_prev = new_node;

            _head = new_node;
        }

        ++_size;
    }

    void push_head(const TwoLinkedLists &list)
    {
        for (int i = list.GetSize() - 1; i >= 0; --i)
        {
            this->push_head(list[i]);
        }
    }

    void pop_head()
    {
        try
        {
            if (_head == nullptr)
            {
                throw std::out_of_range("List empty");
            }

            Node *current = _head;
            _head = _head->_next;

            if (_head)
            {
                _head->_prev = nullptr;
            }

            delete current;
            current = nullptr;

            --_size;
        }

        catch (const std::out_of_range &e)
        {
            std::cout << "\n"
                      << e.what() << "\n";
        }
    }

    void pop_tail()
    {
        try
        {
            Node *current = _head;

            if (_head == nullptr)
            {
                throw std::out_of_range("List empty");
            }

            if (current->_next == nullptr)
            {
                delete _head;
                _head = nullptr;
                --_size;
                return;
            }

            while (current->_next->_next != nullptr)
            {
                current = current->_next;
            }

            delete current->_next;
            current->_next = nullptr;
            --_size;
        }

        catch (const std::out_of_range &e)
        {
            std::cout << "\n"
                      << e.what() << "\n";
        }
    }

    void delete_node(T info)
    {
        Node *current = _head;

        while (current)
        {
            if (current->_info == info)
            {
                if (current->_prev)
                {
                    current->_prev->_next = current->_next;
                }
                else
                {
                    _head = current->_next;
                }

                if (current->_next)
                {
                    current->_next->_prev = current->_prev;
                }

                Node *del = current;
                current = current->_next;

                delete del;

                --_size;
            }
            else
            {
                current = current->_next;
            }
        }
    }

    const T &operator[](int index) const
    {
        Node *current = _head;
        for (int i = 0; i < index; ++i)
        {
            current = current->_next;
        }
        return current->_info;
    }

    T &operator[](int index)
    {
        Node *current = _head;
        for (int i = 0; i < index; ++i)
        {
            current = current->_next;
        }
        return current->_info;
    }

    int GetSize() const
    {
        return _size;
    }
};

export template <typename T>
std::ostream &operator<<(std::ostream &out, const TwoLinkedLists<T> &list)
{
    int size = list.GetSize();
    out << "[";
    for (int i = 0; i < size; ++i)
    {
        out << list[i];
        if (i != size - 1)
        {
            out << ", ";
        }
    }
    out << "]";

    return out;
}