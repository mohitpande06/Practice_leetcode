/**
 * @param {Object|Array} obj
 * @return {Object|Array}
 */
var compactObject = function(obj) {
    // Base case: return falsy values as-is (or null specifically)
    if (obj === null || typeof obj !== 'object') {
        return obj;
    }

    // Handle arrays: recursively compact each element and keep only truthy ones
    if (Array.isArray(obj)) {
        const compacted = [];
        for (const item of obj) {
            const val = compactObject(item);
            if (Boolean(val)) {
                compacted.push(val);
            }
        }
        return compacted;
    }

    // Handle plain objects: recursively compact each value and keep only truthy ones
    const compacted = {};
    for (const key in obj) {
        const val = compactObject(obj[key]);
        if (Boolean(val)) {
            compacted[key] = val;
        }
    }
    return compacted;
};