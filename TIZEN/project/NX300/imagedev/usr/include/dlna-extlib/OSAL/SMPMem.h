#ifndef SMPMEM_H
#define SMPMEM_H

//! Memory operation class
class SMPMemory
{
private:

		//! The private constructor that prevents instancing
        SMPMemory(void) {}

public:

		//! Sets the buffer to a specified value.
        static void Set(void* dest, int value, unsigned long count);
		//! Compares values in two buffers.
        static int  Compare(const void* dest, const void* source, unsigned long count);
		//! Copies values from the source buffer to the destination buffer.
        static void Copy(void* dest, const void* source, unsigned long count);
		//! Moves one buffer to another.
        static void Move(void* dest, const void* source, unsigned long count);
		//! Alocates memory for the given size.
		static void* Malloc(unsigned int size) ;
		//! Free the memory.
		static void Free(void* pPtr ) ;
};



/*!
 * \class SMPMemory
 * \ingroup os
 *
 * SMPMemory class provides the functions used to manage memory. Functions used for 
 * memory allocation and deallocation are not provided. Thus, the user has to 
 * allocate and deallocate memory with new and delete operators.
 */




/*!
 * \fn void SMPMemory::Set(void* dest, int value, unsigned long count)
 *
 * This function sets buffers to a specified value.
 *
 * \param dest Pointer to the destination buffer
 * \param value Value to set
 * \param count Number of value
 */




/*!
 * \fn int SMPMemory::Diff(const void* dest, const void* source, unsigned long count)
 *
 * The Diff() function compares the first \p count bytes of the memory areas \p 
 * dest and \p source. It returns an integer less than, equal to, or greater 
 * than zero if \p dest is found, to be less than, to match, or to be greater 
 * than \p source, respectively.
 *
 * \param dest The destination buffer
 * \param source The source buffer
 * \param count The number of bytes to compare
 *
 * \return The Diff() function returns an integer less than, equal to, or 
 * greater than zero if the first \p count bytes of \p dest is found, to be 
 * less than, to match, or to be greater than the first \p count bytes of \p 
 * source, respectively.
 *
 * \see PCString::Diff()
 */




/*!
 * \fn void SMPMemory::Copy(void* dest, const void* source, unsigned long count) 
 *
 * The Copy() function copies \p count bytes from memory area \p source to 
 * memory area \p dest. The memory areas may not overlap. Use Move() if the 
 * memory areas do overlap.
 *
 * \param dest (out) The new buffer
 * \param source The buffer to copy from
 * \param count The number of bytes to copy
 *
 * \see Move()
 */




/*!
 * \fn void SMPMemory::Move(void* dest, const void* source, unsigned long count) 
 *
 * The Move() function copies \p count bytes from memory area \p source to 
 * memory area \p dest. The memory areas may overlap.
 *
 * \param dest (out) The new buffer
 * \param source The buffer to copy from
 * \param count The number of bytes to copy
 *
 * \see Copy()
 */
#endif // SMPMEM_H


