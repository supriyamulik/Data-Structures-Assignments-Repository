# **Assignment 29**

## **Title**

Write a program to implement multiple queues i.e. two queues using array and perform following operations on it:
- A. Add Queue
- B. Delete from Queue
- C. Display Queue

## **Theory**

Multiple queues can be efficiently implemented in a single array by dividing the array into equal segments, where each segment represents one independent queue. This approach optimizes memory usage and allows multiple queues to operate simultaneously without interference.

**Key Concepts:**

1. **Array Division Strategy**:
   - Divide array into k equal parts for k queues
   - Each queue gets size = total_size / number_of_queues
   - Queue i occupies indices from (i * queue_size) to ((i+1) * queue_size - 1)

2. **Front and Rear Management**:
   - Each queue maintains its own front and rear pointers
   - Front points to the first element position
   - Rear points to the last element position
   - Initially front = rear = -1 (empty queue)

3. **Queue Operations**:
   - **Add (Enqueue)**: Insert element at rear+1 position
   - **Delete (Dequeue)**: Remove element from front position
   - **Display**: Show all elements from front to rear

4. **Index Calculation**:
   - Base index for queue i = i * queue_size
   - Actual array index = base_index + relative_position
   - This maps logical queue position to physical array location

**Algorithm Steps:**

**Add to Queue (Enqueue):**
1. Check if queue is full (rear == queue_size - 1)
2. If full, display overflow message
3. If empty (front == -1), set front = 0
4. Increment rear and insert element at calculated index
5. Display success message

**Delete from Queue (Dequeue):**
1. Check if queue is empty (front == -1 or front > rear)
2. If empty, display underflow message
3. Retrieve element from front position
4. Increment front pointer
5. If queue becomes empty, reset front = rear = -1
6. Display deleted element

**Display Queue:**
1. Check if queue is empty
2. Traverse from front to rear
3. Display all elements in the queue

## **Code**

```cpp
#include <iostream>
using namespace std;

class MultipleQueue_sdm {
private:
    int* arr_sdm;
    int* front_sdm;
    int* rear_sdm;
    int numQueues_sdm;
    int queueSize_sdm;

public:
    MultipleQueue_sdm(int n_sdm, int size_sdm) {
        numQueues_sdm = n_sdm;
        queueSize_sdm = size_sdm;
        arr_sdm = new int[n_sdm * size_sdm];
        front_sdm = new int[n_sdm];
        rear_sdm = new int[n_sdm];

        for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++) {
            front_sdm[i_sdm] = -1;
            rear_sdm[i_sdm] = -1;
        }
    }

    ~MultipleQueue_sdm() {
        delete[] arr_sdm;
        delete[] front_sdm;
        delete[] rear_sdm;
    }

    bool isFull_sdm(int queueNum_sdm) {
        return rear_sdm[queueNum_sdm] == queueSize_sdm - 1;
    }

    bool isEmpty_sdm(int queueNum_sdm) {
        return front_sdm[queueNum_sdm] == -1 || 
               front_sdm[queueNum_sdm] > rear_sdm[queueNum_sdm];
    }

    void add_sdm(int queueNum_sdm, int value_sdm) {
        if (isFull_sdm(queueNum_sdm)) {
            cout << "\nQueue " << queueNum_sdm + 1 << " Overflow! Cannot add element." << endl;
            return;
        }

        if (front_sdm[queueNum_sdm] == -1) {
            front_sdm[queueNum_sdm] = 0;
        }

        rear_sdm[queueNum_sdm]++;
        int index_sdm = queueNum_sdm * queueSize_sdm + rear_sdm[queueNum_sdm];
        arr_sdm[index_sdm] = value_sdm;

        cout << "\nAdded " << value_sdm << " to Queue " << queueNum_sdm + 1 << endl;
    }

    void deleteElement_sdm(int queueNum_sdm) {
        if (isEmpty_sdm(queueNum_sdm)) {
            cout << "\nQueue " << queueNum_sdm + 1 << " Underflow! No elements to delete." << endl;
            return;
        }

        int index_sdm = queueNum_sdm * queueSize_sdm + front_sdm[queueNum_sdm];
        int deleted_sdm = arr_sdm[index_sdm];

        front_sdm[queueNum_sdm]++;

        if (front_sdm[queueNum_sdm] > rear_sdm[queueNum_sdm]) {
            front_sdm[queueNum_sdm] = -1;
            rear_sdm[queueNum_sdm] = -1;
        }

        cout << "\nDeleted " << deleted_sdm << " from Queue " << queueNum_sdm + 1 << endl;
    }

    void display_sdm(int queueNum_sdm) {
        if (isEmpty_sdm(queueNum_sdm)) {
            cout << "\nQueue " << queueNum_sdm + 1 << " is Empty!" << endl;
            return;
        }

        cout << "\nQueue " << queueNum_sdm + 1 << " (Front -> Rear): ";
        for (int i_sdm = front_sdm[queueNum_sdm]; i_sdm <= rear_sdm[queueNum_sdm]; i_sdm++) {
            int index_sdm = queueNum_sdm * queueSize_sdm + i_sdm;
            cout << arr_sdm[index_sdm] << " ";
        }
        cout << endl;
    }
};

int main() {
    int numQueues_sdm, queueSize_sdm, choice_sdm, queueNum_sdm, value_sdm;

    cout << "======================================" << endl;
    cout << "  MULTIPLE QUEUE IMPLEMENTATION" << endl;
    cout << "======================================" << endl;

    cout << "\nEnter number of queues: ";
    cin >> numQueues_sdm;
    cout << "Enter size for each queue: ";
    cin >> queueSize_sdm;

    MultipleQueue_sdm mq_sdm(numQueues_sdm, queueSize_sdm);

    while (true) {
        cout << "\n--- Menu ---" << endl;
        cout << "1. Add to Queue" << endl;
        cout << "2. Delete from Queue" << endl;
        cout << "3. Display Queue" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        if (choice_sdm == 4) break;

        if (choice_sdm >= 1 && choice_sdm <= 3) {
            cout << "Enter queue number (1 - " << numQueues_sdm << "): ";
            cin >> queueNum_sdm;
            queueNum_sdm--;
        }

        switch (choice_sdm) {
            case 1:
                cout << "Enter value to add: ";
                cin >> value_sdm;
                mq_sdm.add_sdm(queueNum_sdm, value_sdm);
                break;

            case 2:
                mq_sdm.deleteElement_sdm(queueNum_sdm);
                break;

            case 3:
                mq_sdm.display_sdm(queueNum_sdm);
                break;

            default:
                cout << "\nInvalid choice! Try again." << endl;
        }
    }

    cout << "\nExiting program. Thank you!" << endl;
    return 0;
}
```
## **Output**
![alt text](image-3.png)
## **Conclusion**

The multiple queue implementation using a single array demonstrates efficient memory management and resource sharing between independent queues operating on FIFO principles with O(1) time complexity for add and delete operations. 