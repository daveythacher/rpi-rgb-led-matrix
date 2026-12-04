#ifndef RING_H
#define RING_H

#include "led-matrix.h"

namespace rgb_matrix {
    /*
     *	Warning only valid on the same coherent NUMA domain!
     *		Concept should work on noncached UMA RAM and write sync'd files. (Not implemented.)
     *	Pipe always work, but may be significantly slower than temporal cache (L2).
     *		RPI code base should be fine with pipe. (Performance is not very critical!)
     */
    template <typename T> class Ring {
            public:
                    Ring(int size = 1);

                    void pop_blocking(T *value);
                    void push_blocking(T *value);
                    bool pop(T *value);
                    bool push(T *value);

            protected:
                    template <typename Z> struct Token {
                            volatile bool owned;
                            Token *next;
                            Z payload;
                    };

                    Token<T> *read, *write;
                    Mutex wlock, rlock;
    };

    struct VSyncToken {
            public:
                    FrameCanvas *other;
                    unsigned framerate_fraction;
    };
}
#endif