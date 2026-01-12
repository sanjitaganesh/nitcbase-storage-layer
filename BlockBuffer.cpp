#include "BlockBuffer.h"
#include "../Disk_Class/Disk.h"
#include <cstring>

//#include <cstdlib>
// the declarations for these functions can be found in "BlockBuffer.h"

BlockBuffer::BlockBuffer(int blockNum) {
  // initialising this.blockNum with the argument
  this->blockNum=blockNum; //member variable used by getHeader(),getRecord()
}

// load the block header into the argument pointer
int BlockBuffer::getHeader(struct HeadInfo *head) {
  unsigned char buffer[BLOCK_SIZE];

  // read the block at this.blockNum into the buffer
  Disk::readBlock(buffer,this->blockNum);

  // populate the numEntries, numAttrs and numSlots fields in *head
    memcpy(&head->blockType, buffer + 0, 4);
    memcpy(&head->pblock,    buffer + 4, 4);
    memcpy(&head->lblock,    buffer + 8, 4);
    memcpy(&head->rblock,    buffer + 12, 4);
    memcpy(&head->numEntries,buffer + 16, 4);
    memcpy(&head->numAttrs,  buffer + 20, 4);
    memcpy(&head->numSlots,  buffer + 24, 4);
    memcpy(head->reserved,   buffer + 28, 4);

  return SUCCESS;
}
// calls the parent class constructor
RecBuffer::RecBuffer(int blockNum) : BlockBuffer(blockNum) {}

// load the record at slotNum into the argument pointer
int RecBuffer::getRecord(union Attribute *rec, int slotNum) {
  HeadInfo head;
  unsigned char buffer[BLOCK_SIZE];

  // get the header using this.getHeader() function
  getHeader(&head);

  int attrCount = head.numAttrs;
  int slotCount = head.numSlots;

  // read the block at this.blockNum into a buffer
  
  Disk::readBlock(buffer,this->blockNum);

  /* record at slotNum will be at offset HEADER_SIZE + slotMapSize + (recordSize * slotNum)
     - each record will have size attrCount * ATTR_SIZE
     - slotMap will be of size slotCount
  */

  int recordSize = attrCount * ATTR_SIZE;
  int slotMapSize=slotCount;

 // Calculate record offset
    unsigned char *slotPointer =
        buffer + HEADER_SIZE + slotMapSize + (slotNum * recordSize);
    
  // load the record into the rec data structure
  memcpy(rec, slotPointer, recordSize);

  return SUCCESS;
}
