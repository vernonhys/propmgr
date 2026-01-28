Property Manager

This is a type-erased property manager supporting Add, Get, Set, and other functions:
1. Add supports adding properties via name. Names must be unique; a unique id is generated upon addition.
2. Get supports retrieving properties added in Step 1 via name or id.
3. Set: Supports modifying properties added in Step 1 via name or id.
4. Remove: Supports batch deletion of properties added in Step 1 via name or id, returning the number of deleted properties.
5. Note: When using pointers for operations, it is recommended to use smart pointers. Raw pointers may encounter const degradation issues after Get operations and dangling pointer problems if released externally.
