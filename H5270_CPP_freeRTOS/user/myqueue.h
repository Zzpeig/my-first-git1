#ifndef  __QUEUE_H
#define  __QUEUE_H

#include "stm32f10x.h"
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"

#define cNew(p,t) p=(t *)pvPortMalloc(sizeof(t));\
                   p->Init();


#define vNew(p,t,x) p=(t *)pvPortMalloc(sizeof(t));\
                   p->Init(x);
									 
#define dNew(p,t,x,y) p=(t *)pvPortMalloc(sizeof(t));\
                  p->Init(x,y);									 


#define GetSize(x) sizeof(x);   


template<class T>
class Queue
{
private:
	
	
	
  u16 maxsize;
public:
	T *base;
  u16 read;
  u16 write;
  explicit Queue();
  //explicit Queue(size_t _size);
  void Init(size_t _size);
	virtual ~Queue();
	bool push(const T& value);
	bool pop();
	T& top();
	const T& top()const;
	size_t size()const;
	void clear();
	void destory();

	bool IsFull()const;
	bool IsEmpty()const;
//   protected:
};


template<class T>
Queue<T>::~Queue()
{
	destory();
}
 
template<class T>
void Queue<T>::destory()
{
	if (base != NULL)
	{
		//delete[] base;
		voPortFree(base);
		base = NULL;
	}
}
 
template<class T>
void Queue<T>::clear()
{
	read = 0;
	write = 0;
	
}
 
template<class T>
size_t Queue<T>::size()const
{
	return (write - read + maxsize) % maxsize;
}
 
template<class T>
const T& Queue<T>::top()const
{
	return base[read];
}
 
template<class T>
T& Queue<T>::top()
{
	return base[read];
}
 
template<class T>
bool Queue<T>::IsFull()const
{
	return (write + 1) % maxsize == read;
}
 
template<class T>
bool Queue<T>::IsEmpty()const
{
	return read == write;
}
 
template<class T>
Queue<T>::Queue()
{
//	T *tmp = new T[128];
//	assert_param(tmp != NULL);
//	base = tmp;
//	maxsize=128;
//	memset(base, 0, maxsize*sizeof(T));
//	read = 0;
//	write = 0;
}
 

template<class T>
void Queue<T>::Init(size_t _size)
{
	
	
	T *tmp= (T*)pvPortMalloc(_size*sizeof(T));
	
	
	assert_param(tmp != NULL);
	base = tmp;
	maxsize=_size;
	memset(base, 0, maxsize*sizeof(T));
	read = 0;
	write = 0;
}
 


template<class T>
bool Queue<T>::push(const T& value)
{
	if (IsFull())
	{
		//cout << "the queue is already full,can not push anymore!" << endl;
		return false;
	}
	base[write] = value;
	write = (write + 1) % maxsize;
	return true;
}
 
template<class T>
bool Queue<T>::pop()
{
	if (IsEmpty())
	{
//		cout << "the queue is already empty,it can not pop anymore!" << endl;
		return false;
	}
	read = (read + 1) % maxsize;
	return true;
}

#define STM32 1

typedef struct {
	
#ifdef GD32	
	uint32_t gpio_periph;
	uint32_t pin;
#endif 
	
#ifdef STM32 	
	GPIO_TypeDef * gpio_periph;
	uint16_t pin;
#endif 	
	
} Ts_gpio ;

typedef struct  {
uint8_t nvic_irq; 
uint8_t nvic_irq_pre_priority;
uint8_t nvic_irq_sub_priority;

} Ts_nvic;

typedef void *(*PTRFUN1)(void *,void *); 
typedef u8 (*PTRFUN)(void *);
typedef u8 *(*PTRFUN2)(void *);
typedef void (*PTRFUN3)(void *);


#define TRUE true
#define FALSE false

#endif

