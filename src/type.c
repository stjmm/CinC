#include "type.h"
#include "base/memory.h"

static type_t void_type = { .kind = TYPE_VOID };
static type_t int_type = { .kind = TYPE_INT };
static type_t uint_type = { .kind = TYPE_UINT };
static type_t long_type = { .kind = TYPE_LONG };
static type_t ulong_type = { .kind = TYPE_ULONG };

type_t *
type_void(void)
{
    return &void_type;
}

type_t *
type_int(void)
{
    return &int_type;
}

type_t *
type_uint(void)
{
    return &uint_type;
}

type_t *
type_long(void)
{
    return &long_type;
}

type_t *
type_ulong(void)
{
    return &ulong_type;
}

type_t *
type_function(
    type_t *return_ty,
    vector params,
    bool variadic)
{
    type_t *ty = xcalloc(1, sizeof(type_t));
    *ty = (type_t){
        .kind = TYPE_FUNCTION,
        .function = {
            .return_ty = return_ty,
            .params = params,
            .variadic = variadic
        }
    };
    return ty;
}

size_t
type_size(const type_t *ty)
{
    switch (ty->kind) {
        case TYPE_INT:
        case TYPE_UINT:
            return 4;
        case TYPE_LONG:
        case TYPE_ULONG:
            return 8;
        default:
            return 0;
    }
}

size_t
type_align(const type_t *ty)
{
    return type_size(ty);
}

bool
type_is_void(const type_t *ty)
{
    return ty->kind == TYPE_VOID;
}

bool
type_is_int(const type_t *ty)
{
    return ty->kind == TYPE_INT;
}

bool
type_is_uint(const type_t *ty)
{
    return ty->kind == TYPE_UINT;
}

bool
type_is_long(const type_t *ty)
{
    return ty->kind == TYPE_LONG;
}

bool
type_is_ulong(const type_t *ty)
{
    return ty->kind == TYPE_ULONG;
}

bool
type_is_function(const type_t *ty)
{
    return ty->kind == TYPE_FUNCTION;
}

bool
type_is_object(const type_t *ty)
{
    return ty && !type_is_function(ty) &&
        !type_is_void(ty);
}

bool
type_is_integer(const type_t *ty)
{
    switch (ty->kind) {
        case TYPE_INT:
        case TYPE_UINT:
        case TYPE_LONG:
        case TYPE_ULONG:
            return true;
        default:
            return false;
    }
}

bool
type_is_arithmetic(const type_t *ty)
{
    return type_is_integer(ty);
}

bool
type_is_scalar(const type_t *ty)
{
    return type_is_integer(ty);
}

bool
type_is_signed(const type_t *ty)
{
    return ty->kind == TYPE_INT || ty->kind == TYPE_LONG;
}

bool
type_compatible(const type_t *a, const type_t *b)
{
    if (a == b)
        return true;

    if (!a || !b)
        return false;

    if (a->kind != b->kind)
        return false;

    switch (a->kind) {
        case TYPE_VOID:
        case TYPE_INT:
        case TYPE_UINT:
        case TYPE_LONG:
        case TYPE_ULONG:
            return true;
        case TYPE_FUNCTION:
            if (!type_compatible(a->function.return_ty,
                        b->function.return_ty)) {
                return false;
            }

            if (a->function.params.count !=
                    b->function.params.count) {
                return false;
            }

            for (size_t i = 0; i < a->function.params.count; i++) {
                type_t *param_a =
                    *VECTOR_GET(&a->function.params, type_t *, i);
                type_t *param_b =
                    *VECTOR_GET(&b->function.params, type_t *, i);

                if (!type_compatible(param_a, param_b))
                    return false;
            }

            return true;
    }
    
    return false;
}

type_t *
type_usual_arithmetic_conversion(type_t *a, type_t *b)
{
    if (a == b)
        return a;

    // Different size, bigger wins
    if (type_size(a) != type_size(b))
        return type_size(a) > type_size(b) ? a : b;

    // Same size difrent signness
    return type_is_signed(a) ? b : a;
}

uint64_t constant_convert(uint64_t value, const type_t *to)
{
    bool is_signed = type_is_signed(to);

    switch (type_size(to)) {
        case 1:
            return is_signed ? (uint64_t)(int8_t)value : (uint8_t)value;
        case 2:
            return is_signed ? (uint64_t)(int16_t)value : (uint16_t)value;
        case 4:
            return is_signed ? (uint64_t)(int32_t)value : (uint32_t)value;
        default:
            return value;
    }
}
