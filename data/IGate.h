
#ifndef IGATE_H
#define IGATE_H

class IGate {
public:
    virtual void openGate() = 0;
    virtual void closeGate() = 0;
    virtual bool isOpen() const = 0;

    virtual ~IGate() {}
};

#endif
