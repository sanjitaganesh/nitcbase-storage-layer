#include "Buffer/StaticBuffer.h"
#include "Buffer/BlockBuffer.h"
//#include "Cache/OpenRelTable.h"
#include "Disk_Class/Disk.h"
//#include "FrontendInterface/FrontendInterface.h"
//#include <iostream>
#include <cstring>
#include <cstdio>

int main(int argc, char *argv[]) {
  Disk disk_run;
  StaticBuffer buffer;

  // create objects for the relation catalog and attribute catalog
  RecBuffer relCatBuffer(RELCAT_BLOCK);
  RecBuffer attrCatBuffer(ATTRCAT_BLOCK);

  HeadInfo relCatHeader;
  HeadInfo attrCatHeader;

  // load the headers of both the blocks into relCatHeader and attrCatHeader.
  // (we will implement these functions later)
  relCatBuffer.getHeader(&relCatHeader);
  attrCatBuffer.getHeader(&attrCatHeader);

  //Debugging
  //printf("REL entries = %d\n", relCatHeader.numEntries);
  //printf("ATTR entries = %d\n", attrCatHeader.numEntries);


  for (int i = 0;i< relCatHeader.numEntries;i++) {

    Attribute relCatRecord[RELCAT_NO_ATTRS]; // will store the record from the relation catalog
    
    relCatBuffer.getRecord(relCatRecord, i);

    std::printf("Relation: %s\n", relCatRecord[RELCAT_REL_NAME_INDEX].sVal);
    int currAttrBlock = ATTRCAT_BLOCK;
    
        while (currAttrBlock != -1) {

            RecBuffer attrBuffer(currAttrBlock);
            HeadInfo attrHeader;
            attrBuffer.getHeader(&attrHeader);

            for (int j = 0; j < attrHeader.numEntries; j++) {

                Attribute attrRecord[ATTRCAT_NO_ATTRS];
                attrBuffer.getRecord(attrRecord, j);

                if (std::strcmp(
                        attrRecord[ATTRCAT_REL_NAME_INDEX].sVal,
                        relCatRecord[RELCAT_REL_NAME_INDEX].sVal) == 0) {

                    const char *type =
                        (attrRecord[ATTRCAT_ATTR_TYPE_INDEX].nVal == NUMBER)
                        ? "NUM" : "STR";

                    std::printf("  %s: %s\n",
                        attrRecord[ATTRCAT_ATTR_NAME_INDEX].sVal,
                        type);
                }
            }

            currAttrBlock = attrHeader.rblock;
        }

        std::printf("\n");
    }
  return 0;
}
