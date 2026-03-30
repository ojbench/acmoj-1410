namespace sjtu
{
    class CrossArray
    {
    private:
        int **cross = nullptr;
        int *len = nullptr;
        int lines = 0;
        int insert_num = 0;

    public:
        explicit CrossArray(int lines) : lines(lines)
        {
            cross = new int *[lines];
            len = new int[lines];
            for (int i = 0; i < lines; i++)
            {
                len[i] = 0;
                cross[i] = nullptr;
            }
        }

        CrossArray(const CrossArray &o)
        {
            lines = o.lines;
            insert_num = o.insert_num;
            cross = new int *[lines];
            len = new int[lines];
            for (int i = 0; i < lines; i++)
            {
                len[i] = o.len[i];
                cross[i] = new int[len[i]];
                for (int j = 0; j < len[i]; j++)
                {
                    cross[i][j] = o.cross[i][j];
                }
            }
        }

        CrossArray &WhichGreater(CrossArray &o)
        {
            int this_sum = 0, o_sum = 0;
            for (int i = 0; i < lines; i++)
                this_sum += len[i];
            for (int i = 0; i < o.lines; i++)
                o_sum += o.len[i];
            if (this_sum >= o_sum)
                return *this;
            return o;
        }

        bool IsSame(const CrossArray &o)
        {
            if (this != &o)
                return false;
            return true;
        }

        bool InsertArrays(const int *Input, int size)
        {
            if (insert_num == lines)
                return false;
            cross[insert_num] = new int[size];
            for (int i = 0; i < size; i++)
            {
                cross[insert_num][i] = Input[i];
            }
            len[insert_num] = size;
            insert_num++;
            return true;
        }

        void AppendArrays(const int *Input, int Line, int size)
        {
            int *temp = new int[len[Line]];
            for (int i = 0; i < len[Line]; i++)
            {
                temp[i] = cross[Line][i];
            }
            delete[] cross[Line];
            cross[Line] = new int[len[Line] + size];
            for (int i = 0; i < len[Line]; i++)
            {
                cross[Line][i] = temp[i];
            }
            for (int i = 0; i < size; i++)
            {
                cross[Line][i + len[Line]] = Input[i];
            }
            len[Line] += size;
            delete[] temp;
        }

        void DoubleCrossLength()
        {
            CrossArray temp(*this);
            for (int i = 0; i < lines; i++)
            {
                delete[] cross[i];
            }
            delete[] cross;
            delete[] len;
            cross = new int *[2 * lines];
            len = new int[2 * lines];
            for (int i = 0; i < lines; i++)
            {
                len[i] = temp.len[i];
                cross[i] = new int[len[i]];
                for (int j = 0; j < len[i]; j++)
                {
                    cross[i][j] = temp.cross[i][j];
                }
            }
            for (int i = lines; i < 2 * lines; i++)
            {
                cross[i] = nullptr;
                len[i] = 0;
            }
            lines = 2 * lines;
        }

        const int *AtArray(int i) { return cross[i]; }

        int &At(int i, int j) { return cross[i][j]; }

        ~CrossArray()
        {
            for (int i = 0; i < lines; i++)
            {
                delete[] cross[i];
                cross[i] = nullptr;
            }
            delete[] cross;
            cross = nullptr;
            delete[] len;
            len = nullptr;
            lines = 0;
            insert_num = 0;
        }
    };
} // namespace sjtu
