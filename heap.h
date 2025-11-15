//
// Created by Ruben on 11/14/2025.
//

#ifndef HEAP_H
#define HEAP_H

#include <vector>
#include <functional>

namespace utec {

  // heap<int>  es equivalente a heap<int, std::vector<int>, std::less<int>>
  // heap<int, std::deque<int>, std::greater<int>>

  // Recorrido del heap
  inline int left_child(const int parent_idx) {  return parent_idx * 2 + 1; }
  inline int right_child(const int parent_idx) {  return parent_idx * 2 + 2; }
  inline int parent(const int child_idx) {  return (child_idx - 1)/ 2; }
  inline bool is_root(const int idx) { return idx == 0; }

  template <
    class T,
    class Container = std::vector<T>,
    class Predicate = std::less<T> >
  class heap {
  private:
    Predicate pred;
    Container data;

    bool has_left_child(const int parent_idx) {
      return left_child(parent_idx) < data.size();
    }

    bool has_right_child(const int parent_idx) {
      return right_child(parent_idx) < data.size();
    }

    void percolate_up(const int idx) {
      // 1. si el idx es root se detiene
      if (is_root(idx)) return;
      // 2. obtener el índice del padre
      int parent_idx = parent(idx);
      // 3. si el valor del child es menor al del padre
      //    detenerse
      if (pred(data[idx], data[parent_idx])) return;
      // 5. intercambio del valor del hijo y del padre
      std::swap(data[idx], data[parent_idx]);
      // 6. Llamada recursiva
      percolate_up(parent_idx);
    }

    void percolate_down(const int idx) {
      // 1. Si no tiene hijo (equivale a no tener hijo izquierdo)
      //    detenerse
      if (has_left_child(idx) == false) return;
      // 2. Obtener el índice del hijo con mayor valor
      auto selected_child_idx = left_child(idx);

      if (has_right_child(idx)) {
        auto right_idx = right_child(idx);
        if (pred(data[selected_child_idx], data[right_idx]))
          selected_child_idx = right_idx;
      }

      // 3. Si el valor hijo seleccionado es menor al valor del padre
      //    entonces se detiene
      if (pred(data[idx], data[selected_child_idx])) {
        std::swap(data[idx], data[selected_child_idx]);
      }

      // 6. Intercambio entre el padre y el hijo seleccionado
      // 7. Llamada recursiva de Percolate Down
      percolate_down(selected_child_idx);
    }

    void heapify(int idx) {
      idx = parent(idx);
      while (idx >= 0) {
        percolate_down(idx);
        --idx;
      }
    }

    public:
    heap() = default;
    // constructor convierte un vector cualquiera a heap
    // utilizando el algoritmo de heapify
    heap(Predicate pred, Container data): pred(pred), data(data) {
      heapify(data.size()-1);
    }

    template <class Iterator>
    heap(Iterator start, Iterator end) {
      copy (start, end, std::back_inserter(data));
      heapify(data.size()-1);
    }

    void push(T value) {
      data.emplace_back(value);
      percolate_up(data.size()-1);
    }

    template <class... Args>
    void emplace(Args...args) {
      data.emplace_back(args...);
    }

    void pop() {
      std::swap(data.back(), data.front());
      data.pop_back();
      percolate_down(0);
    }

    T& top() { return data.front(); }
    const T& top() const { return data.front(); }

    [[nodiscard]] size_t size() const { return data.size(); }
    [[nodiscard]] bool empty() const { return data.size() == 0; }

  };


}


#endif //HEAP_H
