#include <cstddef>

/** 
* @brief Always use powers of 2 for N 
*/

template <typename T, size_t N>
class CircularArray {
private:
    T array[N];
    size_t head = 0;
    size_t tail = 0;
    /**
     * @brief static defines as a single instance
     * for all possible objects of the class, 
     * constexpr is better than const because it 
     * forces compile-time instead of run-time
     * constancy
     */
    size_t static constexpr mask = N-1;
public:
    /* bools are super fast conditional flags in the CPU
    * can be stored on the register and very small overhead
    * use bools whenever its possible, avoid optional<T> 
    * */
    bool full() noexcept{
        return (tail - head) == N; 
    }
    bool insertInArray(T&& data) {
        if (full()) return false;
        array[(tail++)&mask] = std::move(data);
        return true;
    }
    const T* popFromArray() {
        if (head == tail) return nullptr;
        else {
            size_t idx = head&mask;
            head++;
            return &array[idx];
        }
    }
};