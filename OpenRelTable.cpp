#include <cstdlib>
#include <cstring>

#include "OpenRelTable.h"
#include "RelCacheTable.h"
#include "AttrCacheTable.h"

OpenRelTable::OpenRelTable() {

  // initialize relCache and attrCache with nullptr
  for (int i = 0; i < MAX_OPEN; ++i) {
    RelCacheTable::relCache[i] = nullptr;
    AttrCacheTable::attrCache[i] = nullptr;
  }

  /************ Setting21 up Relation Cache entries ************/
  // (we need to populate relation cache with entries for the relation catalog
  //  and attribute catalog.)

  /**** setting up Relation Catalog relation in the Relation Cache Table****/
  RecBuffer relCatBlock(RELCAT_BLOCK);

  Attribute relCatRecord[RELCAT_NO_ATTRS];
  relCatBlock.getRecord(relCatRecord, RELCAT_SLOTNUM_FOR_RELCAT);

  struct RelCacheEntry relCacheEntry;
  RelCacheTable::recordToRelCatEntry(relCatRecord, &relCacheEntry.relCatEntry);
  relCacheEntry.recId.block = RELCAT_BLOCK;
  relCacheEntry.recId.slot = RELCAT_SLOTNUM_FOR_RELCAT;

  // allocate this on the heap because we want it to persist outside this function
  RelCacheTable::relCache[RELCAT_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
  *(RelCacheTable::relCache[RELCAT_RELID]) = relCacheEntry;

  /**** setting up Attribute Catalog relation in the Relation Cache Table ****/

  Attribute attrRelCatRecord[RELCAT_NO_ATTRS];
  relCatBlock.getRecord(attrRelCatRecord, RELCAT_SLOTNUM_FOR_ATTRCAT);

  RelCacheEntry attrCatEntry;
  RelCacheTable::recordToRelCatEntry(attrRelCatRecord,
                                     &attrCatEntry.relCatEntry);

  attrCatEntry.recId.block = RELCAT_BLOCK;
  attrCatEntry.recId.slot  = RELCAT_SLOTNUM_FOR_ATTRCAT;

  RelCacheTable::relCache[ATTRCAT_RELID] =
      (RelCacheEntry*) malloc(sizeof(RelCacheEntry));

  *(RelCacheTable::relCache[ATTRCAT_RELID]) = attrCatEntry;



  /************ Setting up Attribute cache entries ************/
  // (we need to populate attribute cache with entries for the relation catalog
  //  and attribute catalog.)

  /**** setting up Relation Catalog relation in the Attribute Cache Table ****/
  RecBuffer attrCatBlock(ATTRCAT_BLOCK);

  Attribute attrCatRecord[ATTRCAT_NO_ATTRS];

  // iterate through all the attributes of the relation catalog and create a linked
  // list of AttrCacheEntry (slots 0 to 5)
 AttrCacheEntry* head = nullptr;
  AttrCacheEntry* prev = nullptr;

  for (int i = 0; i < RELCAT_NO_ATTRS; i++) {

    attrCatBlock.getRecord(attrCatRecord, i);

    AttrCacheEntry* entry =
        (AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));

    AttrCacheTable::recordToAttrCatEntry(attrCatRecord,
                                         &entry->attrCatEntry);

    entry->recId.block = ATTRCAT_BLOCK;
    entry->recId.slot  = i;
    entry->next = nullptr;

    if (head == nullptr)
      head = entry;
    else
      prev->next = entry;

    prev = entry;
  }


  // set the next field in the last entry to nullptr

  AttrCacheTable::attrCache[RELCAT_RELID] = head;

  /**** setting up Attribute Catalog relation in the Attribute Cache Table ****/
head = nullptr;
  prev = nullptr;

  for (int i = RELCAT_NO_ATTRS;
       i < RELCAT_NO_ATTRS + ATTRCAT_NO_ATTRS;
       i++) {

    attrCatBlock.getRecord(attrCatRecord, i);

    AttrCacheEntry* entry =
        (AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));

    AttrCacheTable::recordToAttrCatEntry(attrCatRecord,
                                         &entry->attrCatEntry);

    entry->recId.block = ATTRCAT_BLOCK;
    entry->recId.slot  = i;
    entry->next = nullptr;

    if (head == nullptr)
      head = entry;
    else
      prev->next = entry;

    prev = entry;
  }

  AttrCacheTable::attrCache[ATTRCAT_RELID] = head;
}


OpenRelTable::~OpenRelTable() {
  // free all the memory that you allocated in the constructor
  for (int i = 0; i < MAX_OPEN; i++) {

    if (RelCacheTable::relCache[i] != nullptr) {
      free(RelCacheTable::relCache[i]);
      RelCacheTable::relCache[i] = nullptr;
    }

    AttrCacheEntry* curr = AttrCacheTable::attrCache[i];
    while (curr != nullptr) {
      AttrCacheEntry* next = curr->next;
      free(curr);
      curr = next;
    }
    AttrCacheTable::attrCache[i] = nullptr;
  }
} 
