#include "ring.h"

namespace rgb_matrix {
    template <typename T> Ring<T>::Ring(int size) {
            Token<T> *head, *ptr = new Token<T>;

            head = ptr;
            for (int i = 1; i < size; i++) {
                    ptr->owned = false;
                    ptr->next = new Token<T>;
                    ptr = ptr->next;
            }

            ptr->owned = false;
            ptr->next = head;
            read = head;
            write = head;
            // TODO: Flush pipeline
    }

    template <typename T> void Ring<T>::pop_blocking(T *value) {
            MutexLock l(&rlock);

            while (!read->owned) {
                //sleep(1);
            }

            *value = read->payload;
            read->owned = false;			// TODO: Force atomic update (byte write)
            read = read->next;
            // TODO: Flush pipeline (owned proceeds lock)
    }

    template <typename T> void Ring<T>::push_blocking(T *value) {
            MutexLock l(&wlock);

            while (write->owned) {
                //sleep(1);
            }

            write->payload = *value;
            // TODO: Flush pipeline (payload proceeds owned)
            write->owned = true;			// TODO: Force atomic update (byte write)
            write = write->next;
            // TODO: Flush pipeline (owned proceeds lock)
    }

    template <typename T> bool Ring<T>::pop(T *value) {
            MutexLock l(&rlock);

            if (read->owned) {
                    *value = read->payload;
                    read->owned = false;		// TODO: Force atomic update (byte write)
                    read = read->next;
                    // TODO: Flush pipeline (owned proceeds lock)
                    return true;
            }
            else {
                    return false;
            }
    }

    template <typename T> bool Ring<T>::push(T *value) {
            MutexLock l(&wlock);

            if (!write->owned) {
                    write->payload = *value;
                    // TODO: Flush pipeline (payload proceeds owned)
                    write->owned = true;		// TODO: Force atomic update (byte write)
                    write = write->next;
                    // TODO: Flush pipeline (owned proceeds lock)
                    return true;
            }
            else {
                    return false;
            }
    }

    template class Ring<VSyncToken>;
}