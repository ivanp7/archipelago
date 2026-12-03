 #############################################################################
 # Copyright (C) 2023-2026 by Ivan Podmazov                                  #
 #                                                                           #
 # This file is part of Archipelago.                                         #
 #                                                                           #
 #   Archipelago is free software: you can redistribute it and/or modify it  #
 #   under the terms of the GNU Lesser General Public License as published   #
 #   by the Free Software Foundation, either version 3 of the License, or    #
 #   (at your option) any later version.                                     #
 #                                                                           #
 #   Archipelago is distributed in the hope that it will be useful,          #
 #   but WITHOUT ANY WARRANTY; without even the implied warranty of          #
 #   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the           #
 #   GNU Lesser General Public License for more details.                     #
 #                                                                           #
 #   You should have received a copy of the GNU Lesser General Public        #
 #   License along with Archipelago. If not, see                             #
 #   <http://www.gnu.org/licenses/>.                                         #
 #############################################################################

# @file
# @brief C bindings of the Archipelago library.

import ctypes as c
import signal


##############################################################################
# Base types
##############################################################################

ARCHI_POINTER_DATA_TAG__POINTER = 0x1
ARCHI_POINTER_DATA_TAG__RCPOINTER = 0x21
ARCHI_POINTER_DATA_TAG__KVLIST = 0x2
ARCHI_POINTER_DATA_TAG__KRCVLIST = 0x42
ARCHI_POINTER_DATA_TAG__DPTR_ARRAY = 0x40000000000000
ARCHI_POINTER_FUNC_TAG__STRING_COMP = 0x1


class archi_pointer_attr_t(c.c_uint64):
    """Pointer attributes.
    """
    TYPE_OFFSET = 64 - 2               # 62
    DATA_TAG_BITS = TYPE_OFFSET - 2    # 60
    PDATA_SHAPE_BITS = TYPE_OFFSET - 6 # 56
    FUNC_TAG_BITS = TYPE_OFFSET        # 62

    DATA_TAG_SEP_BITS = 4

    DATA_SIZE_MAX = (1 <<  PDATA_SHAPE_BITS) - 1 # 0x00FFFFFFFFFFFFFF
    DATA_STRIDE_MAX = 1 << (((1 << (TYPE_OFFSET - PDATA_SHAPE_BITS)) - 1)
                            - (1 << (DATA_TAG_BITS - PDATA_SHAPE_BITS))) # 0x0000800000000000
    DATA_ALIGN_MAX = DATA_STRIDE_MAX
    DATA_TAG_MAX = (1 << DATA_TAG_BITS) - 1 # 0x07FFFFFFFFFFFFFF
    FUNC_TAG_MAX = (1 << FUNC_TAG_BITS) - 1 # 0x3FFFFFFFFFFFFFFF

    TYPE_MASK = 0x3 << TYPE_OFFSET
    DATA_GENERIC = 0x0 << TYPE_OFFSET
    DATA_WRITABLE = 0x1 << TYPE_OFFSET
    DATA_TRANSIENT = 0x2 << TYPE_OFFSET
    FUNCTION = 0x3 << TYPE_OFFSET

    def __repr__(self, /):
        cls_name = self.__class__.__name__

        tag = self.tag

        if self.is_function:
            return f"{cls_name}.function(tag={tag})"

        mem_type = f"writable={self.is_data_writable}" \
                if not self.is_data_transient else "transient=True"

        if tag is None:
            layout = self.layout

            return f"{cls_name}.primitive_data(length={layout[0]}, " \
                    "stride={layout[1]}, alignment={layout[2]}, {mem_type})"
        else:
            return f"{cls_name}.complex_data(tag={tag}, {mem_type})"

    @property
    def is_data(self, /):
        """Check if the attributes describes a data type.
        """
        return not self.is_function

    @property
    def is_data_transient(self, /):
        """Check if the attributes describes data stored in transient memory.
        """
        return self.value & self.__class__.TYPE_MASK == self.__class__.DATA_TRANSIENT

    @property
    def is_data_persistent(self, /):
        """Check if the attributes describes data stored in persistent memory.
        """
        return self.is_data and not self.is_data_transient

    @property
    def is_data_writable(self, /):
        """Check if the attributes describes data stored in persistent, writable memory.
        """
        return self.value & self.__class__.TYPE_MASK == self.__class__.DATA_WRITABLE

    @property
    def is_function(self, /):
        """Check if the attributes describes a function.
        """
        return self.value & self.__class__.TYPE_MASK == self.__class__.FUNCTION

    @property
    def layout(self, /):
        """Extract memory layout parameters: length, stride, alignment.
        """
        if self.is_function:
            return (None, None, None)

        type_offset = self.__class__.TYPE_OFFSET
        pdata_shape_bits = self.__class__.PDATA_SHAPE_BITS

        pdata_shape_split_bits = type_offset - pdata_shape_bits
        pdata_shape_split_mask = (1 << pdata_shape_split_bits) - 1

        shape_split = (self.value >> pdata_shape_bits) & pdata_shape_split_mask
        stride_align_width = pdata_shape_split_mask - shape_split

        if stride_align_width >= pdata_shape_bits:
            return (None, None, None)

        length_width = pdata_shape_bits - stride_align_width
        length = self.value & ((1 << length_width) - 1)

        stride_align = (self.value >> length_width) & ((1 << stride_align_width) - 1)
        alignment_log2 = stride_align_width - stride_align.bit_length()
        alignment = 1 << alignment_log2
        stride = (stride_align + 1) * alignment

        return (length, stride, alignment)

    @property
    def length(self, /):
        """Extract data length.
        """
        return self.layout[0]

    @property
    def stride(self, /):
        """Extract data stride.
        """
        return self.layout[1]

    @property
    def alignment(self, /):
        """Extract data alignment requirement.
        """
        return self.layout[2]

    @property
    def tag(self, /):
        """Extract type tag from the attributes.
        """
        if self.is_data:
            type_offset = self.__class__.TYPE_OFFSET
            data_type_offset = self.__class__.DATA_TAG_BITS

            data_type_bits = type_offset - data_type_offset

            if (self.value >> data_type_offset) & ((1 << data_type_bits) - 1) != 0:
                return None

            return self.value & ((1 << self.__class__.DATA_TAG_BITS) - 1)
        else:
            return self.value & ((1 << self.__class__.FUNC_TAG_BITS) - 1)

    def is_compatible_to(self, sample, /):
        """Check attributes for compatibility.
        """
        if not isinstance(sample, archi_pointer_attr_t):
            raise TypeError

        if self.is_data and sample.is_data:
            tag = self.tag
            sample_tag = sample.tag

            if not tag or not sample_tag: # wildcard
                return True

            if tag is not None and sample_tag is not None:
                return (tag ^ sample_tag) & ((1 << (sample_tag.bit_length() \
                        + self.__class__.DATA_TAG_SEP_BITS)) - 1) == 0
            elif tag is None and sample_tag is None:
                length, stride, alignment = self.layout
                sample_length, sample_stride, sample_alignment = sample.layout

                return (stride == sample_stride) \
                        and (alignment == sample_alignment) \
                        and (length >= sample_length)
            else:
                return False
        elif self.is_function and sample.is_function:
            tag = self.tag
            sample_tag = sample.tag

            if not tag or not sample_tag: # wildcard
                return True

            return tag == sample_tag
        else:
            return False

    @classmethod
    def primitive_data(cls, length, stride=1, alignment=1, writable=False):
        """Compute attributes for a primitive data type.
        """
        if not isinstance(length, int) or not isinstance(stride, int) \
                or not isinstance(alignment, int) or not isinstance(writable, bool):
            raise TypeError

        if length < 0:
            raise ValueError("Length is negative")
        elif stride <= 0:
            raise ValueError("Stride is non-positive")
        elif (alignment <= 0) or ((alignment & (alignment - 1)) != 0):
            raise ValueError("Alignment requirement is not a power of two")
        elif stride % alignment != 0:
            raise ValueError("Stride is not divisible by alignment requirement")
        elif length * stride > cls.DATA_SIZE_MAX:
            raise ValueError("Size (length*stride) exceeds maximum supported value of {cls.DATA_SIZE_MAX} bytes")
        elif stride > cls.DATA_STRIDE_MAX:
            raise ValueError("Stride exceeds maximum supported value of {cls.DATA_STRIDE_MAX} bytes")

        type_offset = cls.TYPE_OFFSET
        pdata_shape_bits = cls.PDATA_SHAPE_BITS
        pdata_shape_split_bits = type_offset - pdata_shape_bits

        stride_align_width = (stride - 1).bit_length()
        shape_split = ((1 << pdata_shape_split_bits) - 1) - stride_align_width

        field_mem_kind = cls.DATA_WRITABLE if writable else cls.DATA_GENERIC
        field_shape_split = shape_split << pdata_shape_bits
        field_stride_align = (stride // alignment - 1) << (pdata_shape_bits - stride_align_width)
        field_length = length

        return cls(field_mem_kind | field_shape_split | field_stride_align | field_length)

    @classmethod
    def complex_data(cls, tag=0, writable=False):
        """Compute attributes for a complex data type.
        """
        if not isinstance(tag, int) or not isinstance(writable, bool):
            raise TypeError

        if tag < 0:
            raise ValueError("Data type tag is negative")
        elif tag > cls.DATA_TAG_MAX:
            raise ValueError("Data type tag exceeds maximum supported value of {cls.DATA_TAG_MAX:016x}")

        field_mem_kind = cls.DATA_WRITABLE if writable else cls.DATA_GENERIC
        field_tag = tag

        return cls(field_mem_kind | field_tag)

    @classmethod
    def function(cls, tag=0):
        """Compute attributes for a function type.
        """
        if not isinstance(tag, int):
            raise TypeError

        if tag < 0:
            raise ValueError("Function type tag is negative")
        elif tag > cls.FUNC_TAG_MAX:
            raise ValueError("Function type tag exceeds maximum supported value of {cls.FUNC_TAG_MAX:016x}")

        field_tag = tag

        return cls(cls.FUNCTION | field_tag)

    @classmethod
    def from_type(cls, c_type, /, writable=False):
        """Compute attributes for a primitive data type.
        """
        tag = getattr(c_type, 'TAG', None)

        if tag is None:
            if isinstance(c_type, c.Array):
                return cls.primitive_data(
                        len(c_type), c.sizeof(c_type._type_),
                        c.alignment(c_type._type_), writable)
            else:
                return cls.primitive_data(
                        1, c.sizeof(c_type), c.alignment(c_type), writable)
        else:
            return cls.complex_data(tag, writable)

    @classmethod
    def from_object(cls, obj, /, writable=False):
        if obj is None:
            return None

        if obj.tag is None:
            return cls.primitive_data(
                    obj.length, obj.stride, obj.alignment, writable)
        else:
            return cls.complex_data(obj.tag, writable)


class archi_pointer_t(c.Structure):
    """Generic wrapper for data pointers with attributes.
    """
    TAG = ARCHI_POINTER_DATA_TAG__POINTER

    POINTEE__ANY = 0
    POINTEE__PDATA = 1
    POINTEE__CDATA = 2
    POINTEE__FUNC = 3

    _fields_ = [('ptr', c.c_void_p),
                ('attr', archi_pointer_attr_t)]

    def assign(self, obj, /, writable=False):
        """Assign pointer fields to refer the specified object.
        """
        if not isinstance(writable, bool):
            raise TypeError

        if obj is not None:
            self.ptr = obj.address_of()
            self.attr = archi_pointer_attr_t.from_object(obj, writable)
        else:
            self.ptr = None
            self.attr = archi_pointer_attr_t.complex_data()


class archi_kvlist_t(c.Structure):
    """List of key-value pairs.
    """
    TAG = ARCHI_POINTER_DATA_TAG__KVLIST

archi_kvlist_t._fields_ = \
        [('next', c.POINTER(archi_kvlist_t)),
         ('key', c.c_char_p),
         ('value', archi_pointer_t)]


class archi_span_t(c.Structure):
    """Object span (address and size).
    """
    _fields_ = [('addr', c.c_void_p),
                ('size', c.c_size_t)]

##############################################################################
# Contexts
##############################################################################

ARCHI_POINTER_DATA_TAG__CONTEXT_INTERFACE = 0x18
ARCHI_POINTER_DATA_TAG__CONTEXT = 0x19


archi_context_slot_index_t = c.c_longlong


class archi_context_slot_t(c.Structure):
    """Context slot designator.
    """
    _fields_ = [('name', c.c_char_p),
                ('index', c.POINTER(archi_context_slot_index_t)),
                ('num_indices', c.c_size_t)]


##############################################################################
# Description of aggregate types
##############################################################################

ARCHI_POINTER_DATA_TAG__AGGR_INTERFACE = 0x28
ARCHI_POINTER_DATA_TAG__AGGR = 0x29
ARCHI_POINTER_DATA_TAG__AGGR_TYPE = 0x2C


class archi_layout_type_t(c.Structure):
    """Size and alignment requirement of a type.
    """
    _fields_ = [('size', c.c_size_t),
                ('alignment', c.c_size_t)]

    def __init__(self, c_type, /):
        self.size = c.sizeof(c_type)
        self.alignment = c.alignment(c_type)


class archi_layout_struct_t(c.Structure):
    """Layout of a structure in memory.
    """
    _fields_ = [('base', archi_layout_type_t),
                ('fam_stride', c.c_size_t)]

    def __init__(self, c_type, fam_elt_type, /):
        self.base = archi_layout_type_t(c_type)
        self.fam_stride = c.sizeof(fam_elt_type)


class archi_layout_array_t(c.Structure):
    """Size, alignment, and length of an array.
    """
    _fields_ = [('base', archi_layout_type_t),
                ('length', c.c_size_t)]

    def __init__(self, c_type, /):
        if issubclass(c_type, c.Array):
            self.base = archi_layout_type_t(c_type._type_)
            self.length = c_type._length_
        else:
            self.base = archi_layout_type_t(c_type)
            self.length = 1


class archi_aggr_member_type__value_t(c.Structure):
    """Description of a value type of an aggregate member.
    """
    _fields_ = [('layout', archi_layout_type_t),
                ('value_tag', archi_pointer_attr_t)]

    def __init__(self, value_type, /, value_tag=0):
        if not isinstance(value_tag, int):
            raise TypeError
        elif value_tag < 0 or value_tag > archi_pointer_attr_t.DATA_TAG_MAX:
            raise ValueError

        self.layout = archi_layout_type_t(value_type)
        self.value_tag = value_tag


class archi_aggr_member_type__pointer_t(c.Structure):
    """Description of a pointer type of an aggregate member.
    """
    class union(c.Union):
        _fields_ = [('pointee_tag', archi_pointer_attr_t),
                    ('pointee_layout', archi_layout_array_t)]

    _anonymous_ = ['u']
    _fields_ = [('layout', archi_layout_type_t),
                ('pointee_kind', c.c_ubyte),
                ('u', union)]

    def __init__(self, ptr_type, pointee_kind, /, pointee_type=None, pointee_tag=0):
        if pointee_kind < archi_pointer_t.POINTEE__ANY \
                or pointee_kind > archi_pointer_t.POINTEE__FUNC:
            raise ValueError
        elif not isinstance(pointee_tag, int):
            raise TypeError
        elif pointee_tag < 0 or pointee_tag > archi_pointer_attr_t.DATA_TAG_MAX:
            raise ValueError

        self.layout = archi_layout_type_t(ptr_type)
        self.pointee_kind = pointee_kind

        if pointee_kind == archi_pointer_t.POINTEE__PDATA:
            self.pointee_layout = archi_layout_array_t(pointee_type)
        elif pointee_kind == archi_pointer_t.POINTEE__CDATA \
                or pointee_kind == archi_pointer_t.POINTEE__FUNC:
            self.pointee_tag = pointee_tag


class archi_aggr_member_type__aggregate_t(c.Structure):
    """Description of an aggregate member type.
    """
    def __init__(self, c_type, /):
        self.layout = archi_layout_type_t(c_type)


class archi_aggr_member_t(c.Structure):
    """Description of an aggregate member.
    """
    KIND_VALUE = 0
    KIND_POINTER = 1
    KIND_AGGREGATE = 2

    class union(c.Union):
        _fields_ = [('layout', c.POINTER(archi_layout_type_t)),
                    ('value', c.POINTER(archi_aggr_member_type__value_t)),
                    ('pointer', c.POINTER(archi_aggr_member_type__pointer_t)),
                    ('aggregate', c.POINTER(archi_aggr_member_type__aggregate_t))]

    _anonymous_ = ['u']
    _fields_ = [('name', c.c_char_p),
                ('offset', c.c_size_t),
                ('length', c.c_size_t),
                ('kind', c.c_int),
                ('u', union)]

    def __init__(self, /, offset, length=1):
        if not isinstance(offset, int):
            raise TypeError
        elif offset < 0:
            raise ValueError
        elif not isinstance(length, int):
            raise TypeError
        elif length < 0:
            raise ValueError

        self.offset = offset
        self.length = length


archi_aggr_member_type__aggregate_t._fields_ = \
        [('layout', archi_layout_type_t),
         ('num_members', c.c_size_t),
         ('members', c.POINTER(archi_aggr_member_t))]


class archi_aggr_type_t(c.Structure):
    """Description of an aggregate type.
    """
    TAG = ARCHI_POINTER_DATA_TAG__AGGR_TYPE

    _fields_ = [('top_level', archi_aggr_member_type__aggregate_t),
                ('init_value', c.c_void_p),
                ('init_value_fam', c.c_void_p)]

    def __init__(self, c_type, /):
        self.top_level = archi_aggr_member_type__aggregate_t(c_type)

##############################################################################
# Directed execution graphs
##############################################################################

ARCHI_POINTER_DATA_TAG__DEXGRAPH_OPERATION = 0x38
ARCHI_POINTER_DATA_TAG__DEXGRAPH_OPERATION_SEQ = 0x39
ARCHI_POINTER_DATA_TAG__DEXGRAPH_TRANSITION = 0x3A
ARCHI_POINTER_DATA_TAG__DEXGRAPH_NODE = 0x3B
ARCHI_POINTER_FUNC_TAG__DEXGRAPH_OPERATION = 0x38
ARCHI_POINTER_FUNC_TAG__DEXGRAPH_TRANSITION = 0x3A

ARCHI_POINTER_DATA_TAG__DEXGRAPH_TRANSITION_DATA__BRANCH = 0x3C
ARCHI_POINTER_FUNC_TAG__DEXGRAPH_CONDITION = 0x3C

##############################################################################
# Concurrent processing
##############################################################################

ARCHI_POINTER_DATA_TAG__THREAD_GROUP = 0x48
ARCHI_POINTER_DATA_TAG__THREAD_LFQUEUE = 0x49
ARCHI_POINTER_FUNC_TAG__THREAD_WORK = 0x48
ARCHI_POINTER_FUNC_TAG__THREAD_CALLBACK = 0x49

ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__THREAD_GROUP_DISPATCH = 0x4A


class archi_thread_group_start_params_t(c.Structure):
    """Thread group creation parameters.
    """
    _fields_ = [('num_threads', c.c_size_t)]

    def __init__(self, /, num_threads):
        self.num_threads = num_threads


class archi_thread_lfqueue_alloc_params_t(c.Structure):
    """Lock-free queue allocation parameters.
    """
    _fields_ = [('capacity', c.c_size_t),
                ('elt_size', c.c_size_t)]

    def __init__(self, /, capacity, elt_size=0):
        if capacity <= 0 or capacity & (capacity - 1) != 0:
            raise ValueError
        elif elt_size < 0:
            raise ValueError

        self.capacity = capacity
        self.elt_size = elt_size

##############################################################################
# Signal management
##############################################################################

ARCHI_POINTER_DATA_TAG__SIGNAL_SET = 0x58
ARCHI_POINTER_DATA_TAG__SIGNAL_FLAGS = 0x59
ARCHI_POINTER_FUNC_TAG__SIGNAL_HANDLER = 0x58

ARCHI_POINTER_DATA_TAG__DEXGRAPH_TRANSITION_DATA__SIGNAL_DETECT = 0x5A

ARCHI_POINTER_DATA_TAG__SIGNAL_HANDLER_DATA__HASHMAP = 0x5C


SIGNALS = ['SIGINT', 'SIGQUIT', 'SIGTERM',              # interruption events
           'SIGCHLD', 'SIGCONT', 'SIGTSTP',             # process events
           'SIGXCPU', 'SIGXFSZ',                        # limit exceeding events
           'SIGPIPE', 'SIGPOLL', 'SIGURG',              # input/output events
           'SIGALRM', 'SIGVTALRM', 'SIGPROF',           # timer events
           'SIGHUP', 'SIGTTIN', 'SIGTTOU', 'SIGWINCH',  # terminal events
           'SIGUSR1', 'SIGUSR2']                        # user-defined events
SIGNAL_RT_MIN = 'SIGRTMIN' # minimum real-time signal
SIGNAL_RT_MAX = 'SIGRTMAX' # maximum real-time signal

NUM_RT_SIGNALS = (signal.SIGRTMAX - signal.SIGRTMIN + 1) \
        if signal.SIGRTMIN <= signal.SIGRTMAX else 0


archi_signal_set_mask_t = c.c_uint32

NUM_SET_MASKS = (len(SIGNALS) + NUM_RT_SIGNALS + (32 - 1)) // 32


class archi_signal_set_t(archi_signal_set_mask_t * NUM_SET_MASKS):
    """Set of POSIX signals.
    """
    class _realtime_signal:
        def __init__(self, signal_set, /, from_max):
            self._signal_set = signal_set
            self._from_max = from_max

        def __getitem__(self, index, /):
            if not self._from_max:
                if index < 0 or index >= NUM_RT_SIGNALS:
                    raise IndexError(f"Real-time signal {SIGNAL_RT_MIN}{index:+} is out of supported range")
            else:
                if index > 0 or index <= -NUM_RT_SIGNALS:
                    raise IndexError(f"Real-time signal {SIGNAL_RT_MAX}{index:+} is out of supported range")

                index += (NUM_RT_SIGNALS - 1)

            index += len(SIGNALS)
            return self._signal_set[index // 32] & (1 << (index % 32)) != 0

        def __setitem__(self, index, value, /):
            if not isinstance(value, bool):
                raise TypeError

            if not self._from_max:
                if index < 0 or index >= NUM_RT_SIGNALS:
                    raise IndexError(f"Real-time signal {SIGNAL_RT_MIN}{index:+} is out of supported range")
            else:
                if index > 0 or index <= -NUM_RT_SIGNALS:
                    raise IndexError(f"Real-time signal {SIGNAL_RT_MAX}{index:+} is out of supported range")

                index += (NUM_RT_SIGNALS - 1)

            index += len(SIGNALS)

            if not value:
                self._signal_set[index // 32] &= ~(1 << (index % 32))
            else:
                self._signal_set[index // 32] |= 1 << (index % 32)

    def __init__(self, /, **kwargs):
        self._rtmin = _realtime_signal(self, False)
        self._rtmax = _realtime_signal(self, True)

        super().__init__(**kwargs)

    def __getattr__(self, key, /):
        """Check if the specified signal is in the set.
        """
        try:
            index = SIGNALS.index(key)
            return self[index // 32] & (1 << (index % 32)) != 0
        except ValueError:
            if key == SIGNAL_RT_MIN:
                return self._rtmin
            elif key == SIGNAL_RT_MAX:
                return self._rtmax
            else:
                raise AttributeError("Unknown signal '{key}'")

    def __setattr__(self, key, value, /):
        if not isinstance(value, bool):
            raise TypeError

        try:
            index = SIGNALS.index(key)

            if not value:
                self[index // 32] &= ~(1 << (index % 32))
            elif value:
                self[index // 32] |= 1 << (index % 32)
        except ValueError:
            if key == SIGNAL_RT_MIN or key == SIGNAL_RT_MAX:
                raise AttributeError("Cannot set real-time signal without an index")
            else:
                raise AttributeError("Unknown signal '{key}'")


class archi_signal_handler_t(c.Structure):
    """Signal handler.
    """
    _fields_ = [('function', c.CFUNCTYPE(None)),
                ('data', c.c_void_p)]

##############################################################################
# Memory handling
##############################################################################

ARCHI_POINTER_DATA_TAG__MEMORY_INTERFACE = 0x68
ARCHI_POINTER_DATA_TAG__MEMORY = 0x69
ARCHI_POINTER_DATA_TAG__MEMORY_MAPPING = 0x6A

ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__MEMORY_MAP_UNMAP_WRAPPER = 0x438
ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__MEMORY_COPY = 0x6D

##############################################################################
# Files
##############################################################################

ARCHI_POINTER_DATA_TAG__FILE_STREAM = 0x78

ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__FILE_READ_WRITE = 0x7A
ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__FILE_SEEK = 0x7B
ARCHI_POINTER_DATA_TAG__DEXGRAPH_OP_DATA__FILE_PRINTF = 0x7C

archi_file_descriptor_t = c.c_int


class archi_file_open_params_t(c.Structure):
    """File opening parameters.
    """
    _fields_ = [('size', c.c_size_t),
                ('readable', c.c_bool),
                ('writable', c.c_bool),
                ('create', c.c_bool),
                ('exclusive', c.c_bool),
                ('truncate', c.c_bool),
                ('append', c.c_bool),
                ('flags', c.c_int),
                ('mode', c.c_int)]

    def __init__(self, /, size=0, readable=False, writable=False, create=False,
                 exclusive=False, truncate=False, append=False, flags=0, mode=0):
        if size < 0:
            raise ValueError
        elif flags < 0:
            raise ValueError
        elif mode < 0:
            raise ValueError

        self.size = size
        self.readable = readable
        self.writable = writable
        self.create = create
        self.exclusive = exclusive
        self.truncate = truncate
        self.append = append
        self.flags = flags
        self.mode = mode


class archi_file_map_params_t(c.Structure):
    """File mapping parameters.
    """
    _fields_ = [('size', c.c_size_t),
                ('offset', c.c_size_t),
                ('ptr_support', c.c_bool),
                ('readable', c.c_bool),
                ('writable', c.c_bool),
                ('shared', c.c_bool),
                ('flags', c.c_int)]

    def __init__(self, /, size=0, offset=0, ptr_support=False,
                 readable=False, writable=False, shared=False, flags=0):
        if size < 0:
            raise ValueError
        elif offset < 0:
            raise ValueError
        elif flags < 0:
            raise ValueError

        self.size = size
        self.offset = offset
        self.ptr_support = ptr_support
        self.readable = readable
        self.writable = writable
        self.shared = shared
        self.flags = flags

##############################################################################
# Shared libraries
##############################################################################

ARCHI_POINTER_DATA_TAG__LIBRARY_HANDLE = 0x88


class archi_library_load_params_t(c.Structure):
    """Shared library loading parameters.
    """
    _fields_ = [('lazy', c.c_bool),
                ('global', c.c_bool),
                ('flags', c.c_int)]

    def __init__(self, /, lazy=False, globl=False, flags=0):
        if flags < 0:
            raise ValueError

        self.lazy = lazy
        setattr(self, 'global', globl)
        self.flags = flags

##############################################################################
# Hashmaps
##############################################################################

ARCHI_POINTER_DATA_TAG__HASHMAP = 0x98
ARCHI_POINTER_FUNC_TAG__HASHMAP_HASH = 0x98


class archi_hashmap_alloc_params_t(c.Structure):
    """Hashmap allocation parameters.
    """
    _fields_ = [('capacity', c.c_size_t)]

    def __init__(self, /, capacity):
        if capacity < 0:
            raise ValueError

        self.capacity = capacity

##############################################################################
# Timers
##############################################################################

ARCHI_POINTER_DATA_TAG__TIMER = 0xC8

##############################################################################
# Types used in input files
##############################################################################

archi_file_ptr_support_header_t = archi_span_t


class archi_app_input_file_header_t(c.Structure):
    """Description of an application input file.
    """
    MAGIC = b'[archi]\x00'

    _fields_ = [('header', archi_file_ptr_support_header_t),
                ('magic', c.c_char * len(MAGIC)),
                ('contents', c.POINTER(archi_kvlist_t))]

    def __init__(self, /):
        self.magic = self.__class__.MAGIC

##############################################################################
# Registry operations: auxiliary structures
##############################################################################

class archi_app_registry_op_data_params_t(c.Structure):
    """Parameter list description for context registry operation data.
    """
    _fields_ = [('context_key', c.c_char_p),
                ('list', c.POINTER(archi_kvlist_t))]

##############################################################################
# Registry operations: data for basic context registry operations
##############################################################################

ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__DELETE = 0x1111
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__ALIAS = 0x1112
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__CREATE_AS = 0x1113
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__CREATE_FROM = 0x1114
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__CREATE_PLIST = 0x1115
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__CREATE_PTR = 0x1116
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__CREATE_DPTR_ARRAY = 0x1117
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__INVOKE = 0x1118
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__UNASSIGN = 0x1119
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__ASSIGN = 0x111A
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__ASSIGN_SLOT = 0x111B
ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__ASSIGN_CALL = 0x111C


class archi_app_registry_op_data__delete_t(c.Structure):
    """Registry operation data: delete a context.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__DELETE

    _fields_ = [('key', c.c_char_p)]


class archi_app_registry_op_data__alias_t(c.Structure):
    """Registry operation data: create a context alias.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__ALIAS

    _fields_ = [('key', c.c_char_p),
                ('original_key', c.c_char_p)]


class archi_app_registry_op_data__create_as_t(c.Structure):
    """Registry operation data: create a context using interface of another context.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__CREATE_AS

    _fields_ = [('key', c.c_char_p),
                ('sample_key', c.c_char_p),
                ('init_params', archi_app_registry_op_data_params_t)]


class archi_app_registry_op_data__create_from_t(c.Structure):
    """Registry operation data: create a context using interface obtained from another context slot.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__CREATE_FROM

    _fields_ = [('key', c.c_char_p),
                ('source_key', c.c_char_p),
                ('source_slot', archi_context_slot_t),
                ('init_params', archi_app_registry_op_data_params_t)]


class archi_app_registry_op_data__create_plist_t(c.Structure):
    """Registry operation data: create a parameter list context.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__CREATE_PLIST

    _fields_ = [('key', c.c_char_p),
                ('params', archi_app_registry_op_data_params_t)]


class archi_app_registry_op_data__create_ptr_t(c.Structure):
    """Registry operation data: create a pointer context.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__CREATE_PTR

    _fields_ = [('key', c.c_char_p),
                ('pointee', archi_pointer_t)]


class archi_app_registry_op_data__create_dptr_array_t(c.Structure):
    """Registry operation data: create a data pointer array context.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__CREATE_DPTR_ARRAY

    _fields_ = [('key', c.c_char_p),
                ('length', c.c_size_t)]

    def __init__(self, /, length):
        self.length = length


class archi_app_registry_op_data__invoke_t(c.Structure):
    """Registry operation data: invoke context call.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__INVOKE

    _fields_ = [('key', c.c_char_p),
                ('slot', archi_context_slot_t),
                ('call_params', archi_app_registry_op_data_params_t)]


class archi_app_registry_op_data__unassign_t(c.Structure):
    """Registry operation data: unset context slot.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__UNASSIGN

    _fields_ = [('key', c.c_char_p),
                ('slot', archi_context_slot_t)]


class archi_app_registry_op_data__assign_t(c.Structure):
    """Registry operation data: set context slot to value.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__ASSIGN

    _fields_ = [('key', c.c_char_p),
                ('slot', archi_context_slot_t),
                ('value', archi_pointer_t)]


class archi_app_registry_op_data__assign_slot_t(c.Structure):
    """Registry operation data: set context slot to value of another context slot.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__ASSIGN_SLOT

    _fields_ = [('key', c.c_char_p),
                ('slot', archi_context_slot_t),
                ('source_key', c.c_char_p),
                ('source_slot', archi_context_slot_t)]


class archi_app_registry_op_data__assign_call_t(c.Structure):
    """Registry operation data: set context slot to result of another context call.
    """
    TAG = ARCHI_POINTER_DATA_TAG__REGISTRY_OP_DATA__ASSIGN_CALL

    _fields_ = [('key', c.c_char_p),
                ('slot', archi_context_slot_t),
                ('source_key', c.c_char_p),
                ('source_slot', archi_context_slot_t),
                ('source_call_params', archi_app_registry_op_data_params_t)]

