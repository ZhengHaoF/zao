/*
 * Zao compiler seed (mother).
 *
 * A self-hosting compiler for the Zao language. It reads Zao source, builds
 * an AST, emits position independent IR and links 32-bit Win32 PE files.
 * The source is pure ASCII (UTF-8 compatible) and compiles itself to a
 * byte identical binary.
 *
 * Copyright (C) 2026 Zao Language Works. All rights reserved.
 */

enum CONST_DEFS
{
    FILE_EOF = -1,
    IDENT_MAX = 256
};
enum ID_TYPE_ENUM
{
    IDT_NUM = 128,
    IDT_FUNC,
    IDT_SYS,
    IDT_GLOBAL,
    IDT_LOCAL,
    IDT_IDENT,
    IDT_ARRAY,
};
enum KEYWORD_CODES
{
    KW_INT_CN = 256,
    KW_INT,
    KW_CHAR_CN,
    KW_CHAR,
    KW_UINT8_CN,
    KW_UINT8,
    KW_UINT16_CN,
    KW_UINT16,
    KW_UINT32_CN,
    KW_UINT32,
    KW_UINT64_CN,
    KW_UINT64,
    KW_ENUM_CN,
    KW_ENUM,
    KW_STRUCT_CN,
    KW_STRUCT,

    KW_IF_CN,
    KW_IF,
    KW_ELSE_CN,
    KW_ELSE,
    KW_SWITCH_CN,
    KW_SWITCH,
    KW_CASE_CN,
    KW_CASE,
    KW_BREAK_CN,
    KW_BREAK,
    KW_DEFAULT_CN,
    KW_DEFAULT,
    KW_WHILE_CN,
    KW_WHILE,
    KW_GOTO_CN,
    KW_GOTO,
    KW_RETURN_CN,
    KW_RETURN,
    KW_SIZEOF_CN,
    KW_SIZEOF,
    KW_CLASS_CN,
    KW_CLASS,
    KW_INHERIT,
    KW_EXTERN,
    KW_NEW_CN,
    KW_NEW,

    TK_ASSIGN,
    TK_QUESTION,
    TK_OR,
    TK_AND,
    TK_PIPE,
    TK_XOR,
    TK_AMP,
    TK_EQ,
    TK_NE,
    TK_LT,
    TK_GT,
    TK_LE,
    TK_GE,
    TK_SHL,
    TK_SHR,
    TK_PLUS,
    TK_MINUS,
    TK_STAR,
    TK_SLASH,
    TK_PCT,
    TK_INC,
    TK_DEC,
    TK_DOT,
    TK_ARROW,
    TK_LBRACKET,

    KW_IDENT
};
enum opcode
{
    ld_local,
    ld_all,
    jmp,
    jmp_sub,
    jmp_zero,
    jmp_nz,
    enter_sub,
    stack_skip,
    exit_sub,
    ld_int,
    ld8 ,
    ld16,
    ld32,
    ld64,
    ld_ch,
    st_int,
    st8 ,
    st16,
    st32,
    st64,
    st_ch,
    op_push,

    op_bor,
    op_bxor,
    op_band,
    op_eq,
    op_ne,
    op_lt,
    op_gt,
    op_le,
    op_ge,
    op_shl,
    op_shr,
    op_add,
    op_sub,
    op_mul,
    op_div,
    op_mod,

    OPEN,
    READ,
    CREA,
    WRIT,
    LSEE,
    CLOS,
    FOPE,
    FWRI,
    FREA,
    FCLO,
    STRL,
    PRTF,
    MALC,
    MSET,
    MCMP,
    REAL,
    FREE,
    MCPY,
    SCPY,
    SNCP,
    SCMP,
    SNCM,
    SCAT,
    SRCH,
    SCHR,
    SDUP,
    EXIT,
    GETK,
    HBIT,
    CLRS,
    ld_addr,
    ld_fn,
    jmp_acc
};
enum dtype
{
    DT_CHAR,
    DT_UINT8,
    DT_UINT16,
    DT_UINT32,
    DT_UINT64,
    DT_INT,
    DT_FUNC,
    DT_PTR = 256,
    DT_PTR2 = 512,
    DT_ARRAY = 1024
};

enum AST_NODE_TYPES
{
    ND_PROGRAM,
    ND_FUNC_DEF,
    ND_VAR_DECL,
    ND_BINARY,
    ND_UNARY,
    ND_IDENT,
    ND_INT_LIT,
    ND_STR_LIT,
    ND_CALL,
    ND_RETURN,
    ND_IF,
    ND_WHILE,
    ND_COND,
    ND_CAST,
    ND_MEMBER,
    ND_INDEX,
    ND_BLOCK,
    ND_EXPR_STMT,
    ND_SWITCH,
    ND_CASE,
    ND_DEFAULT,
    ND_BREAK,
    ND_GOTO,
    ND_LABEL,
    ND_EMPTY,
    ND_SIZEOF,
    ND_STRUCT_DEF,
    ND_ENUM_DEF,
    ND_DECL_GROUP,
    ND_GLOBAL_DECL,
    ND_FUNC_DECL,
    ND_INDIRECT_CALL,
    ND_CLASS_DEF,
    ND_NEW
};

enum target_backend { TGT_VM, TGT_PE, TGT_ELF, TGT_C };
enum frontend_t { FRONT_DEFAULT, FRONT_IR };

enum
{
    lk_sys_count = 30,
    lk_getmainargs = 30,
    lk_set_app_type = 31,
    lk_imp_count = 32
};
enum
{
lk_patch_rel, lk_patch_data, lk_patch_iat, lk_patch_code
};
enum x86_regs{EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI};

enum { VM_SLOTS = 131072 };

struct sym_t
{
    int tok_id;
    int hash;
    char *str;
    int id_kind;
    int dtype;
    int addr;
    int struct_name;
    int id_type_bak;
    int dt_size_bak;
    int addr_bak;
    int is_defined;
    int param_count;
    int fn_argc;
    int func_ret_type;
} *g_sym_tail,*g_symtab,*sym_main,*sym_start,*sym_self;

struct member_t
{
    struct sym_t *member_sym;
    int offset_val;
    int dtype;
    struct member_t *linked_struct;
} **g_member_list;

struct method_t
{
    struct sym_t *name_sym;
    struct sym_t *func_sym;
    int param_count;
    int ret_type;
};

struct class_t
{
    int parent_id;
    int method_count;
    int vtable_addr;
    struct method_t *method_slot;
    struct sym_t *make_sym;
} *g_classes;

struct label_patch_t
{
    int *addr;
    int line;
    struct label_patch_t  *next_patch;
};

struct label_t
{
    char *name;
    int is_defined;
    int target_addr;
    struct label_patch_t  *pending_patches;
    struct label_t *next_label;
    } *g_labels;

struct patch_t
{
    int *addr;
    struct sym_t *func_ident;
    int line;
    struct patch_t *next_pending_ref;
} *g_func_patches;

struct node_t
{
    int type;
    char *val;
    struct node_t **child;
    int child_count;
    int child_cap;
    int operand;
    int dtype;
    int flag;
    int line;
    struct sym_t *sym;
    int syn_type;
    int ptr_depth;
    int text_len;
    int off_base;
    char *type_name;
    struct sym_t *type_sym;
    struct sym_t *parent_sym;
    int fn_argc;
};

struct target_mod_t
{
    int *code;
    int code_slots;
    char *data;
    int data_len;
    int entry_slot;
};

struct FILE
{
    char *_ptr;
    int _cnt;
    char *_base;
    int _flag;
    int _file;
    int _charbuf;
    int _bufsiz;
    char *_tmpfname;
};

struct lk_patch_item_t
{
    int pos;
    int type;
    int target;
    struct lk_patch_item_t *next;
};

uint8_t  *g_src_ptr ,
        *l_g_src_ptr,
        *bak_g_src_ptr,
        *lk_mcode,
        *lk_import,
        *lk_reloc_buf;

char   *g_project_name,
        *g_version,
        *g_copyright,
        *g_project_info,
        *g_data,
        *g_data_base,
        **g_opname,
        *g_src_name,
        **lk_sys_name,
        **lk_sys_dll,
        *g_word_buf,
        *g_str_buf,
        *g_out_name,
        *g_ir_out_name,
        *cw_num_buf;

int   *g_code,
        *g_code_base,
        *l_g_code,
        *g_case_patches,
        *g_break_patches,
        *g_default_patches,
        *g_dt_size,
        g_next_dt,
        g_tok_code,
        g_word_val,
        g_decl_dtype,
        g_local_off,
        g_line,
        bak_g_line,
        g_print_src,
        g_print_ins,
        g_hash_size,
        src_buf_size,
        *g_next_ins,
        *bak_g_next_ins,
        *g_stack_top ,
        *g_stack_top_bak,
        lk_mcode_len,
        lk_mcode_cap,
        *lk_map,
        *lk_reloc,
        lk_reloc_count,
        lk_reloc_cap,
        *lk_imp_use,
        *lk_imp_idx,
        lk_imp_len,
        lk_iat_off,
        lk_imp_func_count,
        g_backend,
        g_frontend,
        g_print_ast,
        lk_imp_b,
        lk_reloc_b,
        g_str_len,
        g_entry_slot,
        g_optimize,
        g_break_depth,
        g_case_count,
        g_cur_ret_type,
        i,j;

struct lk_patch_item_t *lk_patch_list;

struct node_t *g_ast;

struct target_mod_t *g_module;

int *g_addr_slot, g_addr_slot_count, g_addr_slot_cap;

int *g_sys_argc;

struct node_t *parse_stmt();
void sem_func_def(struct node_t *node, int ret_type);
int calc_hash(char *key)
{
    int h, g, a, b, c, d;
    h = 0;
    while (*key)
    {
        a = h << 4;
        h = a + *key;
        key = key + 1;
        g = h & 0xf0000000;
        if (g)
        {
            b = g >> 24;
            h = h ^ b;
        }
        c = ~g;
        h = h & c;
    }
    return h;
}
int align_pos(int pre_aligned_val, int align_unit)
{return ((pre_aligned_val + align_unit - 1) & (~(align_unit - 1)));}
int is_alpha_us(char ch){return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_';}
int is_isdigit(char ch){return ch >= '0' && ch <= '9';}
void sym_add_keyword(int tok_id, char *s)
{
    int hash,len;
    len = strlen(s);
    hash = calc_hash(s);
    g_sym_tail->str = malloc(len + 1);
    if (!g_sym_tail->str) { printf("out of memory: keyword '%s'\n", s); exit(-1); }
    strcpy(g_sym_tail->str, s);
    g_sym_tail->hash = hash;
    g_tok_code = g_sym_tail->tok_id = IDT_IDENT;
    g_sym_tail->tok_id = tok_id;
    ++g_sym_tail;
}
void sym_add_sysfunc(int tok_id, char *s)
{
    int hash,len;
    len = strlen(s);
    hash = calc_hash(s);
    g_sym_tail->str = malloc(len + 1);
    if (!g_sym_tail->str) { printf("out of memory: system function name '%s'\n", s); exit(-1); }
    strcpy(g_sym_tail->str, s);
    g_sym_tail->hash = hash;
    g_tok_code = g_sym_tail->tok_id = IDT_IDENT;
    g_sym_tail->id_kind = IDT_SYS;
    g_sym_tail->dtype = DT_INT;
    g_sym_tail->addr = tok_id;
    g_sym_tail->is_defined = 1;
    ++g_sym_tail;
}
void sym_add_token(char *s)
{
    int hash,len;
    len = strlen(s);
    hash = calc_hash(s);
    g_sym_tail = g_symtab;
    while (g_sym_tail->tok_id)
    {
        if (hash == g_sym_tail->hash && !strcmp(g_sym_tail->str, s))
        {
            g_tok_code = g_sym_tail->tok_id;
            return;
        }
        ++g_sym_tail;
    }
    if ((int)g_sym_tail - (int)g_symtab > src_buf_size - sizeof(struct sym_t))
    {
        printf("symbol table is full, cannot insert '%s'\n", s);
        exit(-1);
    }
    g_sym_tail->str = malloc(len + 1);
    strcpy(g_sym_tail->str, s);
    g_sym_tail->hash = hash;
    g_tok_code = g_sym_tail->tok_id = IDT_IDENT;
    g_sym_tail->fn_argc = -1;
    g_sym_tail->func_ret_type = DT_INT;
}
void lex_next()
{
    uint8_t *first_char; int ident_len,cur_char,overflow_reported,nchars,comment_line;

    ident_len = 0;

    while (g_tok_code = cur_char = *g_src_ptr)
    {
        ++g_src_ptr;
        switch (cur_char)
        {
            case 'a': case 'b': case 'c': case 'd': case 'e': case 'f': case 'g': case 'h': case 'i': case 'j': case 'k':
            case 'l': case 'm': case 'n': case 'o': case 'p': case 'q': case 'r': case 's': case 't': case 'u': case 'v':
            case 'w': case 'x': case 'y': case 'z': case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G':
            case 'H': case 'I': case 'J': case 'K': case 'L': case 'M': case 'N': case 'O': case 'P': case 'Q': case 'R':
            case 'S': case 'T': case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z': case '_':

                parse_ident:
                first_char = g_src_ptr - 1;
                while (is_alpha_us(*g_src_ptr) || is_isdigit(*g_src_ptr) || (*g_src_ptr >= 0x80 && *g_src_ptr <= 0xFF))
                {
                    g_src_ptr++;
                }
                ident_len = g_src_ptr - first_char;
                if (ident_len >= IDENT_MAX)
                {
                    printf("%d: identifier is too long\n", g_line);
                    exit(-1);
                }
                memcpy(g_word_buf, first_char, ident_len);
                g_word_buf[ident_len] = 0;
                sym_add_token(g_word_buf);
                return;

            case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':

                if (g_word_val = cur_char - '0')
                {
                    overflow_reported = 0;
                    while (*g_src_ptr >= '0' && *g_src_ptr <= '9')
                    {
                        if (!overflow_reported && (g_word_val > 214748364 || (g_word_val == 214748364 && *g_src_ptr > '7')))
                        { printf("%d: warning: decimal integer literal exceeds the 32-bit range\n", g_line); overflow_reported = 1; }
                        g_word_val = g_word_val * 10 + *g_src_ptr++ - '0';
                    }
                }else if (*g_src_ptr == 'x' || *g_src_ptr == 'X')
                {
                    if (!(is_isdigit(*(g_src_ptr + 1)) || (*(g_src_ptr + 1) >= 'a' && *(g_src_ptr + 1) <= 'f') || (*(g_src_ptr + 1) >= 'A' && *(g_src_ptr + 1) <= 'F')))
                    { printf("%d: hex constant is missing digits\n", g_line); exit(-1); }
                    while ((cur_char = *++g_src_ptr) && ((cur_char >= '0' && cur_char <= '9') || (cur_char >= 'a' && cur_char <= 'f') || (cur_char >= 'A' && cur_char <= 'F')))
                    {
                        g_word_val = g_word_val * 16 + (cur_char & 15) + (cur_char >= 'A' ? 9 : 0);
                    }
                }else
                {
                    while (*g_src_ptr >= '0' && *g_src_ptr <= '7')
                    {
                        g_word_val = g_word_val * 8 + *g_src_ptr++ - '0';
                    }
                    if (*g_src_ptr == '8' || *g_src_ptr == '9')
                    { printf("%d: invalid digit 8/9 in an octal constant\n", g_line); exit(-1); }
                }
                g_tok_code = IDT_NUM;
                return;

            case '#':

                printf("%d: warning: preprocessor directives are not supported, line ignored\n", g_line);
                while (*g_src_ptr != 0 && *g_src_ptr != '\n')
                {
                    ++g_src_ptr;
                }
                break;

            case '\n':

                if (g_print_src)
                {
                    printf("%d: %.*s", g_line, g_src_ptr - l_g_src_ptr, l_g_src_ptr);
                    l_g_src_ptr = g_src_ptr;
                }
                ++g_line;

                case ' ': case '\t': case '\v': case '\f': case '\r':
                break;

            case '\'':
            case '"':

                g_str_len = 0;
                nchars = 0;
                while (*g_src_ptr != 0 && *g_src_ptr != cur_char)
                {
                    nchars = nchars + 1;
                    if ((g_word_val = *g_src_ptr++) == '\\')
                    {
                        if (*g_src_ptr == 0) { printf("%d: incomplete escape sequence\n", g_line); exit(-1); }
                        switch (g_word_val = *g_src_ptr++)
                        {
                            case 'n': g_word_val = '\n'; break; case 't': g_word_val = '\t'; break;
                            case 'v': g_word_val = '\v'; break; case 'f': g_word_val = '\f'; break;
                            case 'r': g_word_val = '\r'; break; case '0': g_word_val = 0; break;
                            case '\\': g_word_val = '\\'; break; case '\'': g_word_val = '\''; break;
                            case '"': g_word_val = '"'; break;
                            default: printf("%d: warning: unknown escape sequence '\\%c'\n", g_line, g_word_val); break;
                        }
                    }
                    if (cur_char == '"')
                    {
                        g_str_buf[g_str_len] = g_word_val;
                        g_str_len = g_str_len + 1;
                    }
                }
                if (*g_src_ptr == 0) { printf("%d: unterminated string or char constant\n", g_line); exit(-1); }
                ++g_src_ptr;
                if (cur_char == '"')
                {
                    g_str_buf[g_str_len] = 0;
                    g_word_val = g_str_len;
                }else
                {
                    if (nchars == 0) { printf("%d: empty char constant\n", g_line); exit(-1); }
                    if (nchars > 1) { printf("%d: warning: multi-character char constant\n", g_line); }
                    g_tok_code = IDT_NUM;
                }
                return;

            case '/':

                if (*g_src_ptr == '/')
                {
                    while (*g_src_ptr != 0 && *g_src_ptr != '\n')
                    {
                        ++g_src_ptr;
                    }
                } else if(*g_src_ptr == '*')
                {
                    comment_line = g_line;
                    g_src_ptr++;
                    while (*g_src_ptr && !(*g_src_ptr == '*' && *(g_src_ptr + 1) == '/'))
                    {
                        if (*g_src_ptr == '\n')
                        {
                            g_line++;
                        }
                        g_src_ptr++;
                    }
                    if (*g_src_ptr)
                    {
                        g_src_ptr = g_src_ptr + 2;
                    }else
                    {
                        printf("%d: unterminated block comment (started at line %d)\n", g_line, comment_line);
                        exit(-1);
                    }
                }else
                {
                    g_tok_code = TK_SLASH;
                    return;
                }
                break;

            case '!':

                if (*g_src_ptr == '=')
                {
                    ++g_src_ptr;g_tok_code = TK_NE;
                }
                return;

            case '=':

                if (*g_src_ptr == '=')
                {
                    ++g_src_ptr;
                    g_tok_code = TK_EQ;
                } else
                {
                    g_tok_code = TK_ASSIGN;
                }
                return;

            case '+':

                if (*g_src_ptr == '+')
                {
                    ++g_src_ptr;
                    g_tok_code = TK_INC;
                } else
                {
                    g_tok_code = TK_PLUS;
                }
                return;

            case '-':

                if (*g_src_ptr == '-')
                {
                    ++g_src_ptr;
                    g_tok_code = TK_DEC;
                } else if (*g_src_ptr == '>')
                {
                    ++g_src_ptr;
                    g_tok_code = TK_ARROW;
                } else
                {
                    g_tok_code = TK_MINUS;
                }
                return;

            case '*':

                g_tok_code = TK_STAR;
                return;

            case '%':

                g_tok_code = TK_PCT;
                return;

            case '|':

                if (*g_src_ptr == '|')
                {
                    ++g_src_ptr;
                    g_tok_code = TK_OR;
                } else
                {
                    g_tok_code = TK_PIPE;
                }
                return;

            case '&':

                if (*g_src_ptr == '&')
                {
                    ++g_src_ptr;
                    g_tok_code = TK_AND;
                } else
                        g_tok_code = TK_AMP;
                return;

            case '^':

                g_tok_code = TK_XOR;
                return;

            case '<':

                if (*g_src_ptr == '=')
                {
                    ++g_src_ptr;
                    g_tok_code = TK_LE;
                } else if (*g_src_ptr == '<')
                {
                    ++g_src_ptr;
                    g_tok_code = TK_SHL;
                } else
                        g_tok_code = TK_LT;
                return;

            case '>':

                if (*g_src_ptr == '=')
                {
                    ++g_src_ptr;
                    g_tok_code = TK_GE;
                } else if (*g_src_ptr == '>')
                {
                    ++g_src_ptr;
                    g_tok_code = TK_SHR;
                } else
                        g_tok_code = TK_GT;
                return;

            case '[':

                g_tok_code = TK_LBRACKET;
                return;

            case '?':

                g_tok_code = TK_QUESTION;
                return;

            case '.':

                g_tok_code = TK_DOT;
                return;

            default:

                if(cur_char >= 0x80 && cur_char <= 0xFF)
                {
                    goto parse_ident;
                }
                if (cur_char == '@' || cur_char == '$' || cur_char == '`' || cur_char == '\\')
                { printf("%d: illegal character '%c' (0x%x)\n", g_line, cur_char, cur_char); exit(-1); }
                g_tok_code = cur_char;
                return;
        }
    }
}

struct node_t* node_new(int node_type, char *val)
{
    struct node_t *node;
    node = malloc(sizeof(struct node_t));
    if (node == ((void *)0)) { printf("out of memory: creating an AST node\n"); exit(-1); }
    if (node == ((void *)0)) return ((void *)0);
    node->type = node_type;
    node->val = val;
    node->child = ((void *)0);
    node->child_count = 0;
    node->child_cap = 0;
    node->operand = 0;
    node->dtype = 0;
    node->flag = 0;
    node->line = g_line;
    node->sym = ((void *)0);
    node->syn_type = 0;
    node->ptr_depth = 0;
    node->text_len = 0;
    node->off_base = 0;
    node->type_name = ((void *)0);
    node->type_sym = ((void *)0);
    node->parent_sym = ((void *)0);
    node->fn_argc = -1;
    return node;
}

void node_add_child(struct node_t *parent_node, struct node_t *child)
{
    int new_cap, k;
    struct node_t **new_tab;

    new_tab = ((void *)0);
    if (parent_node->child_count >= parent_node->child_cap)
    {
        if (parent_node->child_cap == 0){new_cap = 8;} else {new_cap = parent_node->child_cap * 2;}
        new_tab = malloc(new_cap * 4);
        if (!new_tab) { printf("out of memory: growing the child array\n"); exit(-1); }
        k = 0;
        while (k < parent_node->child_count) {new_tab[k] = parent_node->child[k]; ++k;}
        if (parent_node->child != ((void *)0)) free(parent_node->child);
        parent_node->child = new_tab;
        parent_node->child_cap = new_cap;
    }
    parent_node->child[parent_node->child_count] = child;
    parent_node->child_count = parent_node->child_count + 1;
}

void free_ast(struct node_t *node)
{
    int k;

    if (node == ((void *)0))
    return;

    k = 0;
    while (k < node->child_count)
    {
        free_ast(node->child[k]);
        k++;
    }

    if (node->child != ((void *)0))
    {
        free(node->child);
    }

    if (node->type == ND_STR_LIT && node->val != ((void *)0))
    {
        free(node->val);
    }

    free(node);
}

char *node_name(int type)
{
    switch (type)
    {
        case ND_PROGRAM: return "Program";
        case ND_FUNC_DEF: return "FuncDef";
        case ND_VAR_DECL: return "VarDecl";
        case ND_BINARY: return "BinaryExpr";
        case ND_UNARY: return "UnaryExpr";
        case ND_IDENT: return "Ident";
        case ND_INT_LIT: return "IntLit";
        case ND_STR_LIT: return "StrLit";
        case ND_CALL: return "Call";
        case ND_RETURN: return "Return";
        case ND_IF: return "If";
        case ND_WHILE: return "While";
        case ND_COND: return "CondExpr";
        case ND_CAST: return "Cast";
        case ND_MEMBER: return "MemberAccess";
        case ND_INDEX: return "Index";
        case ND_BLOCK: return "Block";
        case ND_EXPR_STMT: return "ExprStmt";
        case ND_SWITCH: return "Switch";
        case ND_CASE: return "Case";
        case ND_DEFAULT: return "Default";
        case ND_BREAK: return "Break";
        case ND_GOTO: return "Goto";
        case ND_LABEL: return "Label";
        case ND_EMPTY: return "Empty";
        case ND_SIZEOF: return "Sizeof";
        case ND_STRUCT_DEF: return "StructDef";
        case ND_ENUM_DEF: return "EnumDef";
        case ND_DECL_GROUP: return "DeclGroup";
        case ND_GLOBAL_DECL: return "GlobalDecl";
        case ND_FUNC_DECL: return "FuncDecl";
        case ND_INDIRECT_CALL: return "IndirectCall";
        case ND_CLASS_DEF: return "ClassDef";
        case ND_NEW: return "NewExpr";
        default: return "UnknownNode";
    }
    return "UnknownNode";
}

void print_ast(struct node_t *node, int depth)
{
    int k;
    if (!node) return;
    k = 0;
    while (k < depth)
    {
        printf("  ");
        ++k;
    }
    printf("%s", node_name(node->type));

    if (node->val && node->val[0])
        printf(" %s", node->val);
    printf("[line %d type %d operand %d]\n", node->line, node->dtype, node->operand);
    k = 0;

    while (k < node->child_count)
    {
        print_ast(node->child[k], depth + 1);
        ++k;
    }
}

struct label_t *find_label(char *name)
{
    struct label_t *label;
    label = g_labels;
    while (label)
    {
        if (strcmp(label->name, name) == 0)
        {
            return label;
        }
        label = label->next_label;
    }
    return ((void *)0);
}

struct label_t *add_label(char *name)
{
    struct label_t *label;
    label = malloc(sizeof(struct label_t));
    if (!label) { printf("out of memory: label '%s'\n", name); exit(-1); }
    label->name = strdup(name);
    if (!label->name) { printf("out of memory: label name '%s'\n", name); exit(-1); }
    label->is_defined = 0;
    label->target_addr = 0;
    label->pending_patches = ((void *)0);
    label->next_label = g_labels;
    g_labels = label; return label;
}
int is_type_token(int token)
{
    return token == KW_INT || token == KW_INT_CN || token == KW_CHAR || token == KW_CHAR_CN ||
         token == KW_UINT8 || token == KW_UINT8_CN || token == KW_UINT16 || token == KW_UINT16_CN ||
         token == KW_UINT32 || token == KW_UINT32_CN || token == KW_UINT64 || token == KW_UINT64_CN ||
         token == KW_STRUCT || token == KW_STRUCT_CN || token == KW_CLASS_CN || token == KW_CLASS;
}
void emit_load(int type)
{
    if (type <= DT_INT || type >= DT_PTR)
    {
        if (type == DT_UINT8){*++g_code = ld8;}
        else if (type == DT_UINT16){*++g_code = ld16;}
        else if (type == DT_UINT32){*++g_code = ld32;}
        else if (type == DT_UINT64){*++g_code = ld64;}
        else{*++g_code = (type == DT_CHAR) ? ld_ch : ld_int;}
    }
}
void emit_store(int type)
{
    if (type == DT_UINT8){*++g_code = st8;}
    else if (type == DT_UINT16){*++g_code = st16;}
    else if (type == DT_UINT32){*++g_code = st32;}
    else if (type == DT_UINT64){*++g_code = st64;}
    else{*++g_code = (type == DT_CHAR) ? st_ch : st_int;}
}
int elem_size(int type)
{
    if (type >= DT_PTR2){return sizeof(int);}
    if (type >= DT_PTR){return g_dt_size[type - DT_PTR];}
    return 1;
}

void parse_type_name(struct node_t *node)
{
    node->syn_type = 0;
    node->type_name = ((void *)0);
    node->type_sym = ((void *)0);
    node->ptr_depth = 0;
    if (is_type_token(g_tok_code))
    {
        node->syn_type = g_tok_code;
        if (g_tok_code == KW_STRUCT || g_tok_code == KW_STRUCT_CN || g_tok_code == KW_CLASS_CN || g_tok_code == KW_CLASS)
        {
            lex_next();
            if (g_tok_code == IDT_IDENT)
            {
                node->type_sym = g_sym_tail;
                node->type_name = g_sym_tail->str;
                lex_next();
            }
        }else
        {
            lex_next();
        }
    }
}

void parse_fptr_decl(struct node_t *decl)
{
    struct node_t *param;
    int count;
    lex_next();
    if (g_tok_code != TK_STAR) { printf("%d: function pointer declarator must be (*name)\n", g_line); exit(-1); }
    lex_next();
    if (g_tok_code != IDT_IDENT) { printf("%d: function pointer declarator is missing a name\n", g_line); exit(-1); }
    decl->sym = g_sym_tail;
    decl->val = g_sym_tail->str;
    lex_next();
    if (g_tok_code != ')') { printf("%d: function pointer declarator must be (*name)\n", g_line); exit(-1); }
    lex_next();
    if (g_tok_code != '(') { printf("%d: function pointer declarator is missing a parameter type list\n", g_line); exit(-1); }
    lex_next();
    count = 0;
    while (g_tok_code != ')')
    {
        if (!g_tok_code) { printf("%d: function pointer parameter list is not closed\n", g_line); exit(-1); }
        param = node_new(ND_VAR_DECL, "");
        parse_type_name(param);
        if (!param->syn_type) { printf("%d: function pointer parameters must be type names\n", g_line); exit(-1); }
        while (g_tok_code == TK_STAR) { lex_next(); }
        ++count;
        if (g_tok_code == ',') lex_next();
        else if (g_tok_code != ')') { printf("%d: expected ',' between function pointer parameters\n", g_line); exit(-1); }
    }
    lex_next();
    decl->fn_argc = count ? count : -2;
}

int binary_right_prec(int token)
{
    if (token == TK_EQ || token == TK_NE){return TK_LT;}
    if (token >= TK_LT && token <= TK_GE){return TK_SHL;}
    if (token == TK_SHL || token == TK_SHR){return TK_PLUS;}
    if (token >= TK_STAR && token <= TK_PCT){return TK_INC;}
    return token + 1;
}

void patch_label()
{
    struct label_t *label, *tmp_label;
    struct label_patch_t *label_patch, *tmp_patch;

    struct patch_t *patch_fn,*tmp_func_patch;

    label = g_labels;
    while (label)
    {
        if (!label->is_defined && label->pending_patches)
        {
            printf("error: undefined label '%s' (jumped from line %d)\n", label->name, label->pending_patches->line);
            exit(-1);
        }
        label_patch = label->pending_patches;
        while (label_patch)
        {
            tmp_patch = label_patch;
            label_patch = label_patch->next_patch;
            free(tmp_patch);
        }
        tmp_label = label;
        label = label->next_label;
        free(tmp_label->name);
        free(tmp_label);
    }
    g_labels = ((void *)0);

    patch_fn = g_func_patches;
    while (patch_fn)
    {
        if (!patch_fn->func_ident->is_defined)
        {
            printf("error: function '%s' is declared but not defined (referenced from line %d)\n", patch_fn->func_ident->str, patch_fn->line);
            exit(-1);
        }
        *(patch_fn->addr) = patch_fn->func_ident->addr;
        tmp_func_patch = patch_fn;
        patch_fn = patch_fn->next_pending_ref;
        free(tmp_func_patch);
    }
    g_func_patches = ((void *)0);
}

struct node_t *parse_func_params()
{
    struct node_t *blk, *decl;
    blk = node_new(ND_BLOCK, "");
    lex_next();
    while (g_tok_code != ')')
    {
        if (!g_tok_code) { printf("%d: parameter list not closed, expected ')'\n", g_line); exit(-1); }
        decl = node_new(ND_VAR_DECL, "");
        parse_type_name(decl);
        if ((decl->syn_type == KW_STRUCT || decl->syn_type == KW_STRUCT_CN || decl->syn_type == KW_CLASS_CN || decl->syn_type == KW_CLASS) && !decl->type_sym)
        {
            printf("%d: bad struct declaration\n", g_line);
            exit(-1);
        }
        while (g_tok_code == TK_STAR)
        {
            lex_next();
            decl->ptr_depth = decl->ptr_depth + 1;
        }
        if (g_tok_code == '(')
        {
            parse_fptr_decl(decl);
        }else
        {
            if (g_tok_code != IDT_IDENT)
            {
                printf("%d: bad parameter declaration\n", g_line);
                exit(-1);
            }
            decl->sym = g_sym_tail;
            decl->val = g_sym_tail->str;
            lex_next();
        }

        node_add_child(blk, decl);
        if (g_tok_code == ',')
        lex_next();
        else if (g_tok_code != ')')
        { printf("%d: expected ',' between parameters\n", g_line); exit(-1); }
    }
    lex_next();
    return blk;
}

void parse_class_def(struct node_t *grp)
{
    struct node_t *def, *tmpl, *member, *func_node, *param_blk, *body_blk, *decl;
    struct sym_t *tmp_tail;
    int tmp_code;
    char *name;

    if (!grp->type_sym) { printf("%d: class definition needs a name\n", g_line); exit(-1); }
    def = node_new(ND_CLASS_DEF, grp->type_name);
    def->type_sym = grp->type_sym;
    def->type_name = grp->type_name;
    if (g_tok_code == KW_INHERIT || g_tok_code == KW_EXTERN)
    {
        lex_next();
        if (g_tok_code != IDT_IDENT) { printf("%d: expected a parent class name after 'inherit'\n", g_line); exit(-1); }
        def->parent_sym = g_sym_tail;
        lex_next();
    }
    if (g_tok_code != '{') { printf("%d: class definition is missing '{'\n", g_line); exit(-1); }
    lex_next();
    while (g_tok_code != '}')
    {
        if (!g_tok_code) { printf("%d: class definition not closed, expected '}'\n", g_line); exit(-1); }
        tmpl = node_new(ND_VAR_DECL, "");
        parse_type_name(tmpl);
        if ((tmpl->syn_type == KW_STRUCT || tmpl->syn_type == KW_STRUCT_CN || tmpl->syn_type == KW_CLASS_CN || tmpl->syn_type == KW_CLASS) && !tmpl->type_sym)
        { printf("%d: bad type declaration\n", g_line); exit(-1); }
        while (g_tok_code != ';')
        {
            member = node_new(ND_VAR_DECL, "");
            member->syn_type = tmpl->syn_type;
            member->type_name = tmpl->type_name;
            member->type_sym = tmpl->type_sym;
            while (g_tok_code == TK_STAR)
            {
                lex_next();
                member->ptr_depth = member->ptr_depth + 1;
            }
            if (g_tok_code == '(')
            {
                parse_fptr_decl(member);
            }else
            {
                if (g_tok_code != IDT_IDENT)
                { printf("%d: invalid class member definition\n", g_line); exit(-1); }
                member->sym = g_sym_tail;
                member->val = g_sym_tail->str;
                lex_next();
                if (g_tok_code == '(')
                {
                    func_node = node_new(ND_FUNC_DEF, member->val);
                    func_node->syn_type = tmpl->syn_type;
                    func_node->type_name = tmpl->type_name;
                    func_node->type_sym = tmpl->type_sym;
                    func_node->ptr_depth = member->ptr_depth;
                    param_blk = parse_func_params();
                    func_node->flag = param_blk->child_count;
                    node_add_child(func_node, param_blk);
                    if (g_tok_code != '{') { printf("%d: class methods must be defined inline\n", g_line); exit(-1); }
                    lex_next();
                    while (is_type_token(g_tok_code))
                    {
                        tmpl = node_new(ND_VAR_DECL, "");
                        parse_type_name(tmpl);
                        if ((tmpl->syn_type == KW_STRUCT || tmpl->syn_type == KW_STRUCT_CN || tmpl->syn_type == KW_CLASS_CN || tmpl->syn_type == KW_CLASS) && !tmpl->type_sym)
                        { printf("%d: bad struct declaration\n", g_line); exit(-1); }
                        while (g_tok_code != ';')
                        {
                            decl = node_new(ND_VAR_DECL, "");
                            decl->syn_type = tmpl->syn_type;
                            decl->type_name = tmpl->type_name;
                            decl->type_sym = tmpl->type_sym;
                            while (g_tok_code == TK_STAR)
                            {
                                lex_next();
                                decl->ptr_depth = decl->ptr_depth + 1;
                            }
                            if (g_tok_code == '(')
                            {
                                parse_fptr_decl(decl);
                            }else
                            {
                                if (g_tok_code != IDT_IDENT)
                                { printf("%d: bad local variable declaration\n", g_line); exit(-1); }
                                decl->sym = g_sym_tail;
                                decl->val = g_sym_tail->str;
                                lex_next();
                            }
                            node_add_child(param_blk, decl);
                            if (g_tok_code == ',')
                            lex_next();
                            else if (g_tok_code != ';')
                            { printf("%d: expected ',' between local variables\n", g_line); exit(-1); }
                        }
                        lex_next();
                    }
                    body_blk = node_new(ND_BLOCK, "");
                    while (g_tok_code != '}')
                    {
                    if (!g_tok_code) { printf("%d: method body not closed, expected '}'\n", g_line); exit(-1); }
                    node_add_child(body_blk, parse_stmt());
                    }
                    lex_next();
                    node_add_child(func_node, body_blk);
                    name = malloc(strlen(grp->type_name) + strlen(member->val) + 2);
                    if (!name) { printf("out of memory: method name mangling\n"); exit(-1); }
                    strcpy(name, grp->type_name);
                    strcat(name, ".");
                    strcat(name, member->val);
                    tmp_code = g_tok_code;
                    tmp_tail = g_sym_tail;
                    sym_add_token(name);
                    func_node->sym = g_sym_tail;
                    g_tok_code = tmp_code;
                    g_sym_tail = tmp_tail;
                    free(name);
                    node_add_child(def, func_node);
                    goto end_class_members;
                }
            }
            node_add_child(def, member);
            if (g_tok_code == ',')
            lex_next();
            else if (g_tok_code != ';')
            { printf("%d: expected ',' between class fields\n", g_line); exit(-1); }
        }
        lex_next();
        end_class_members: ;
    }
    lex_next();
    node_add_child(grp, def);
}

void parse_toplevel(struct node_t *grp)
{
    struct node_t *def, *tmpl, *member;
    int sign;
    if (g_tok_code == KW_STRUCT || g_tok_code == KW_STRUCT_CN)
    {
        grp->syn_type = g_tok_code;
        lex_next();
        if (g_tok_code == IDT_IDENT)
        {
            grp->type_sym = g_sym_tail;
            grp->type_name = g_sym_tail->str;
            lex_next();
        }
        if (g_tok_code == '{')
        {
            def = node_new(ND_STRUCT_DEF, "");
            def->type_sym = grp->type_sym;
            def->type_name = grp->type_name;
            lex_next();
            while (g_tok_code != '}')
            {
                if (!g_tok_code) { printf("%d: struct definition not closed, expected '}'\n", g_line); exit(-1); }
                tmpl = node_new(ND_VAR_DECL, "");
                parse_type_name(tmpl);
                if ((tmpl->syn_type == KW_STRUCT || tmpl->syn_type == KW_STRUCT_CN || tmpl->syn_type == KW_CLASS_CN || tmpl->syn_type == KW_CLASS) && !tmpl->type_sym)
                {
                    printf("%d: bad struct declaration\n", g_line);
                    exit(-1);
                }
                while (g_tok_code != ';')
                {
                    member = node_new(ND_VAR_DECL, "");
                    member->syn_type = tmpl->syn_type;
                    member->type_name = tmpl->type_name;
                    member->type_sym = tmpl->type_sym;
                    while (g_tok_code == TK_STAR)
                    {
                        lex_next();
                        member->ptr_depth = member->ptr_depth + 1;
                    }
                    if (g_tok_code == '(')
                    {
                        parse_fptr_decl(member);
                    }else
                    {
                        if (g_tok_code != IDT_IDENT)
                        {
                        printf("%d: invalid struct member definition\n", g_line);
                        exit(-1);
                        }
                        member->sym = g_sym_tail;
                        member->val = g_sym_tail->str;
                        lex_next();
                    }
                    node_add_child(def, member);
                    if (g_tok_code == ',')
                    lex_next();
                    else if (g_tok_code != ';')
                    { printf("%d: expected ',' between struct members\n", g_line); exit(-1); }
                }
                lex_next();
            }
            lex_next();
            node_add_child(grp, def);
        }
    }
    else if (g_tok_code == KW_CLASS_CN || g_tok_code == KW_CLASS)
    {
        grp->syn_type = g_tok_code;
        lex_next();
        if (g_tok_code == IDT_IDENT)
        {
            grp->type_sym = g_sym_tail;
            grp->type_name = g_sym_tail->str;
            lex_next();
        }
        if (g_tok_code == '{' || g_tok_code == KW_INHERIT || g_tok_code == KW_EXTERN)
        {
            parse_class_def(grp);
        }
    }
    else if (g_tok_code == KW_ENUM || g_tok_code == KW_ENUM_CN)
    {
        grp->syn_type = g_tok_code;
        lex_next();
        if (g_tok_code != '{')
        lex_next();
        if (g_tok_code == '{')
        {
            def = node_new(ND_ENUM_DEF, "");
            lex_next();
            while (g_tok_code != '}')
            {
                if (!g_tok_code) { printf("%d: enum definition not closed, expected '}'\n", g_line); exit(-1); }
                if (g_tok_code != IDT_IDENT)
                {
                    printf("%d: invalid enum member identifier %d\n", g_line, g_tok_code);
                    exit(-1);
                }
                member = node_new(ND_VAR_DECL, g_sym_tail->str);
                member->sym = g_sym_tail;
                lex_next();
                if (g_tok_code == TK_ASSIGN)
                {
                    lex_next();
                    sign = 1;
                    if (g_tok_code == TK_MINUS)
                    {
                        sign = -1;
                        lex_next();
                    }else if (g_tok_code == TK_PLUS)
                    {
                        lex_next();
                    }
                    if (g_tok_code != IDT_NUM)
                    {
                        printf("%d: invalid enum initializer\n", g_line);
                        exit(-1);
                    }
                    member->flag = 1;
                    member->operand = sign * g_word_val;
                    lex_next();
                }
                node_add_child(def, member);
                if (g_tok_code == ',')
                lex_next();
                else if (g_tok_code != '}')
                { printf("%d: expected ',' between enum members\n", g_line); exit(-1); }
            }
            lex_next();
            node_add_child(grp, def);
        }
    }
    else if (is_type_token(g_tok_code))
    {
        grp->syn_type = g_tok_code;
        lex_next();
    }
}

struct node_t *parse_expr(int prec)
{
    int t, j, arith, old_len;
    char *new_val;
    struct node_t *node, *right;
    struct sym_t *cur_sym;

    node = ((void *)0);
    switch (g_tok_code)
    {
        case IDT_IDENT:

            cur_sym = g_sym_tail;
            lex_next();
            if (g_tok_code == '(')
            {
                node = node_new(ND_CALL, cur_sym->str);
                node->sym = cur_sym;
                lex_next();
                t = 0;
                while (g_tok_code != ')')
                {
                    if (!g_tok_code) { printf("%d: argument list not closed, expected ')'\n", g_line); exit(-1); }
                    node_add_child(node, parse_expr(TK_ASSIGN)); ++t;
                    if (g_tok_code == ',')lex_next();
                    else if (g_tok_code != ')')
                    { printf("%d: expected ',' between arguments\n", g_line); exit(-1); }
                }
                lex_next();
                node->operand = t;
            }else
            {
                node = node_new(ND_IDENT, cur_sym->str);
                node->sym = cur_sym;
            }
            break;

        case KW_NEW_CN:
        case KW_NEW:

            lex_next();
            if (g_tok_code != IDT_IDENT)
            { printf("%d: expected a class name after 'new'\n", g_line); exit(-1); }
            node = node_new(ND_NEW, g_sym_tail->str);
            node->type_sym = g_sym_tail;
            node->type_name = g_sym_tail->str;
            lex_next();
            break;

        case 0:
            printf("%d: incomplete expression, unexpected end\n", g_line);
            exit(-1);

        case IDT_NUM:

            node = node_new(ND_INT_LIT, "");
            node->operand = g_word_val;
            lex_next();
            break;

        case '"':

            node = node_new(ND_STR_LIT, "");
            node->text_len = g_word_val;
            node->val = malloc(node->text_len + 1);
            t = 0;
            while (t < node->text_len) { node->val[t] = g_str_buf[t]; ++t; }
            node->val[node->text_len] = 0;
            lex_next();
            while (g_tok_code == '"')
            {
                old_len = node->text_len;
                new_val = malloc(old_len + g_word_val + 1);
                t = 0;
                while (t < old_len) { new_val[t] = node->val[t]; ++t; }
                j = 0;
                while (j < g_word_val) { new_val[old_len + j] = g_str_buf[j]; ++j; }
                new_val[old_len + g_word_val] = 0;
                free(node->val);
                node->val = new_val;
                node->text_len = old_len + g_word_val;
                lex_next();
            }
            break;

        case KW_SIZEOF:
        case KW_SIZEOF_CN:

            lex_next();
            if (g_tok_code == '(')
            {
                lex_next();
            }else
            {
                printf("%d: sizeof must be followed by '('\n", g_line);
                exit(-1);
            }
            node = node_new(ND_SIZEOF, "");
            parse_type_name(node);
            while (g_tok_code == TK_STAR) { lex_next(); node->ptr_depth = node->ptr_depth + 1; }
            if (g_tok_code == ')')
            {
                lex_next();
            }else
            {
                printf("%d: expected ')' after sizeof\n", g_line);
                exit(-1);
            }
            break;

        case '(':

            lex_next();
            if (is_type_token(g_tok_code))
            {
                node = node_new(ND_CAST, "");
                parse_type_name(node);
                while (g_tok_code == TK_STAR) { lex_next(); node->ptr_depth = node->ptr_depth + 1; }
                if (g_tok_code == ')')
                {
                    lex_next();
                }else
                {
                    printf("%d: invalid cast\n", g_line);
                    exit(-1);
                }
                node_add_child(node, parse_expr(TK_INC));
            }else
            {
                node = parse_expr(TK_ASSIGN);
                if (g_tok_code == ')')
                {
                    lex_next();
                }else
                {
                    printf("%d: expected ')'\n", g_line);
                    exit(-1);
                }
            }
            break;

        case TK_STAR:

            lex_next();
            node = node_new(ND_UNARY, "*");
            node->operand = TK_STAR;
            node_add_child(node, parse_expr(TK_INC));
            break;

        case TK_AMP:

            lex_next();
            node = node_new(ND_UNARY, "&");
            node->operand = TK_AMP;
            node_add_child(node, parse_expr(TK_INC));
            break;

        case '!':

            lex_next();
            node = node_new(ND_UNARY, "!");
            node->operand = '!';
            node_add_child(node, parse_expr(TK_INC));
            break;

        case '~':

            lex_next();
            node = node_new(ND_UNARY, "~");
            node->operand = '~';
            node_add_child(node, parse_expr(TK_INC));
            break;

        case TK_PLUS:

            lex_next();
            node = node_new(ND_UNARY, "+");
            node->operand = TK_PLUS;
            node_add_child(node, parse_expr(TK_INC));
            break;

        case TK_MINUS:

            lex_next();
            if (g_tok_code == IDT_NUM)
            {
                node = node_new(ND_INT_LIT, "");
                node->operand = -g_word_val; lex_next();
            }else
            {
                node = node_new(ND_UNARY, "-");
                node->operand = TK_MINUS;
                node_add_child(node, parse_expr(TK_INC));
            }
            break;

        case TK_INC:
        case TK_DEC:

            t = g_tok_code; lex_next();
            node = node_new(ND_UNARY, "++/--");
            node->operand = t;
            node_add_child(node, parse_expr(TK_INC));
            break;

        default: printf("%d: invalid expression\n", g_line);exit(-1);
    }
    while (g_tok_code >= prec || g_tok_code == '(')
    {
        arith = g_tok_code;
        switch (arith)
        {
            case '(':

                lex_next();
                right = node_new(ND_INDIRECT_CALL, "");
                node_add_child(right, node);
                t = 0;
                while (g_tok_code != ')')
                {
                    if (!g_tok_code) { printf("%d: argument list not closed, expected ')'\n", g_line); exit(-1); }
                    node_add_child(right, parse_expr(TK_ASSIGN)); ++t;
                    if (g_tok_code == ',')lex_next();
                    else if (g_tok_code != ')')
                    { printf("%d: expected ',' between arguments\n", g_line); exit(-1); }
                }
                lex_next();
                right->operand = t;
                node = right;
                break;

            case TK_QUESTION:

                lex_next();
                right = node_new(ND_COND, "?:");
                node_add_child(right, node);
                node_add_child(right, parse_expr(TK_ASSIGN));
                if (g_tok_code == ':')
                {
                    lex_next();
                }else
                {
                    printf("%d: conditional expression is missing ':'\n", g_line);
                    exit(-1);
                }
                node_add_child(right, parse_expr(TK_QUESTION));
                node = right;
                break;

            case TK_ASSIGN:

                lex_next();
                right = node_new(ND_BINARY, "=");
                right->operand = TK_ASSIGN;
                node_add_child(right, node);
                node_add_child(right, parse_expr(TK_ASSIGN));
                node = right;
                break;

            case TK_OR:

                lex_next();
                right = node_new(ND_BINARY, "||");
                right->operand = TK_OR;
                node_add_child(right, node);
                node_add_child(right, parse_expr(TK_AND));
                node = right;
                break;

            case TK_AND:

                lex_next();
                right = node_new(ND_BINARY, "&&");
                right->operand = TK_AND;
                node_add_child(right, node);
                node_add_child(right, parse_expr(TK_PIPE));
                node = right;
                break;

            case TK_PLUS:

                lex_next();
                right = node_new(ND_BINARY, "+");
                right->operand = TK_PLUS;
                node_add_child(right, node);
                node_add_child(right, parse_expr(TK_STAR));
                node = right;
                break;

            case TK_MINUS:

                lex_next();
                right = node_new(ND_BINARY, "-");
                right->operand = TK_MINUS;
                node_add_child(right, node);
                node_add_child(right, parse_expr(TK_STAR));
                node = right;
                break;

            case TK_INC:
            case TK_DEC:

                right = node_new(ND_UNARY, "Postfix ++/--");
                right->operand = arith; right->flag = 1;
                node_add_child(right, node);
                node = right;
                lex_next();
                break;

            case TK_DOT:
            case TK_ARROW:

                lex_next();
                if (g_tok_code != IDT_IDENT)
                {
                    printf("%d: expected a struct member\n", g_line);
                    exit(-1);
                }
                right = node_new(ND_MEMBER, g_sym_tail->str);
                right->sym = g_sym_tail;
                right->operand = arith;
                node_add_child(right, node);
                node = right;
                lex_next();
                break;

            case TK_LBRACKET:

                lex_next();
                right = node_new(ND_INDEX, "[]");
                node_add_child(right, node);
                node_add_child(right, parse_expr(TK_ASSIGN));
                if (g_tok_code == ']')
                {
                    lex_next();
                }else
                {
                    printf("%d: expected ']'\n", g_line);
                    exit(-1);
                }
                node = right;
                break;

            default:
                if (arith >= TK_PIPE && arith <= TK_PCT)
                {
                    lex_next();
                    right = node_new(ND_BINARY, "Binary");
                    right->operand = arith;
                    node_add_child(right, node);
                    node_add_child(right, parse_expr(binary_right_prec(arith)));
                    node = right;
                }else
                {
                    printf("%d: compile error, code = %d\n", g_line, g_tok_code);
                    exit(-1);
                }
        }
    }
    return node;
}

struct node_t *parse_stmt()
{
    struct node_t *node;
    struct sym_t *ident;

    node = ((void *)0);
    switch (g_tok_code)
    {
        case IDT_IDENT:

        ident = g_sym_tail;
        bak_g_src_ptr = g_src_ptr;
        bak_g_line = g_line;
        lex_next();
        if (g_tok_code == ':')
        {
            node = node_new(ND_LABEL, ident->str);
            lex_next();
            node_add_child(node, parse_stmt());
            return node;
        }else
        {
            g_src_ptr = bak_g_src_ptr;
            g_line = bak_g_line;
            g_tok_code = IDT_IDENT;
            g_sym_tail = ident;
        }
        node = node_new(ND_EXPR_STMT, "");
        node_add_child(node, parse_expr(TK_ASSIGN));
        if (g_tok_code == ';')
        lex_next();
        else
        {
            printf("%d: expected semicolon\n", g_line);
            exit(-1);
        }
        return node;

        case KW_IF:
        case KW_IF_CN:

        lex_next();
        if (g_tok_code == '(')
        lex_next();
        else
        {
            printf("%d: expected '('\n", g_line);
            exit(-1);
        }
        node = node_new(ND_IF, "");
        node_add_child(node, parse_expr(TK_ASSIGN));
        if (g_tok_code == ')')
        lex_next();
        else
        {
            printf("%d: expected ')'\n", g_line);
            exit(-1);
        }
        node_add_child(node, parse_stmt());
        if (g_tok_code == KW_ELSE || g_tok_code == KW_ELSE_CN)
        {
            lex_next();
            node_add_child(node, parse_stmt());
        }
        return node;

        case KW_SWITCH:
        case KW_SWITCH_CN:

        lex_next();
        if (g_tok_code == '(')
        lex_next();
        else
        {
            printf("%d: expected '('\n", g_line);
            exit(-1);
        }
        node = node_new(ND_SWITCH, "");
        node_add_child(node, parse_expr(TK_ASSIGN));
        if (g_tok_code == ')')
        lex_next();
        else
        {
            printf("%d: expected ')'\n", g_line);
            exit(-1);
        }
        node_add_child(node, parse_stmt());
        return node;

        case KW_CASE:
        case KW_CASE_CN:

        node = node_new(ND_CASE, "");
        lex_next();
        node_add_child(node, parse_expr(TK_PIPE));
        if (g_tok_code == ':')
        lex_next();
        else
        {
            printf("%d: expected ':'\n", g_line);
            exit(-1);
        }
        node_add_child(node, parse_stmt());
        return node;

        case KW_BREAK:
        case KW_BREAK_CN:

        lex_next();
        if (g_tok_code == ';')
        lex_next();
        else
        {
            printf("%d: expected semicolon\n", g_line);
            exit(-1);
        }
        return node_new(ND_BREAK, "");

        case KW_DEFAULT:
        case KW_DEFAULT_CN:

        lex_next();
        if (g_tok_code == ':')
        lex_next();
        else
        {
            printf("%d: expected ':'\n", g_line);
            exit(-1);
        }
        node = node_new(ND_DEFAULT, "");
        node_add_child(node, parse_stmt());
        return node;

        case KW_GOTO:
        case KW_GOTO_CN:

        lex_next();
        if (g_tok_code != IDT_IDENT)
        {
            printf("%d: expected a label name after 'goto'\n", g_line);
            exit(-1);
        }
        node = node_new(ND_GOTO, g_sym_tail->str);
        lex_next();
        if (g_tok_code != ';')
        {
            printf("%d: expected ';' after 'goto'\n", g_line);
            exit(-1);
        }
        lex_next();
        return node;

        case KW_WHILE:
        case KW_WHILE_CN:

        lex_next();
        if (g_tok_code == '(')
        lex_next();
        else
        {
            printf("%d: expected '('\n", g_line);
            exit(-1);
        }
        node = node_new(ND_WHILE, "");
        node_add_child(node, parse_expr(TK_ASSIGN));
        if (g_tok_code == ')')
        lex_next();
        else
        {
            printf("%d: expected ')'\n", g_line);
            exit(-1);
        }
        node_add_child(node, parse_stmt());
        return node;

        case KW_RETURN:
        case KW_RETURN_CN:

        lex_next();
        node = node_new(ND_RETURN, "");
        if (g_tok_code != ';')
        node_add_child(node, parse_expr(TK_ASSIGN));
        if (g_tok_code == ';')
        lex_next();
        else
        {
            printf("%d: expected semicolon\n", g_line);
            exit(-1);
        }
        return node;

        case '{':

        lex_next();
        node = node_new(ND_BLOCK, "");
        while (g_tok_code != '}')
        {
            if (!g_tok_code) { printf("%d: block not closed, expected '}'\n", g_line); exit(-1); }
            node_add_child(node, parse_stmt());
        }
        lex_next();
        return node;

        case ';':

        lex_next();
        return node_new(ND_EMPTY, "");

        default:
        node = node_new(ND_EXPR_STMT, "");
        node_add_child(node, parse_expr(TK_ASSIGN));
        if (g_tok_code == ';')
        lex_next();
        else
        {
            printf("%d: expected semicolon\n", g_line);
            exit(-1);
        }
    }
    return node;
}

int sem_base_type(int token)
{
    if (token == KW_CHAR || token == KW_CHAR_CN) return DT_CHAR;
    if (token == KW_UINT8 || token == KW_UINT8_CN) return DT_UINT8;
    if (token == KW_UINT16 || token == KW_UINT16_CN) return DT_UINT16;
    if (token == KW_UINT32 || token == KW_UINT32_CN) return DT_UINT32;
    if (token == KW_UINT64 || token == KW_UINT64_CN) return DT_UINT64;
    return DT_INT;
}

int sem_ret_type(struct node_t *node)
{
    int type;
    type = sem_base_type(node->syn_type);
    if (node->syn_type == KW_STRUCT || node->syn_type == KW_STRUCT_CN || node->syn_type == KW_CLASS_CN || node->syn_type == KW_CLASS)
    {
        type = 0;
        if (node->type_sym) type = node->type_sym->struct_name;
    }
    return type + node->ptr_depth * DT_PTR;
}
int sem_type(struct node_t *node)
{
    if (node->fn_argc != -1) return DT_FUNC + DT_PTR;
    return sem_ret_type(node);
}

int sem_expr(struct node_t *node)
{
    int t, u, k;
    struct node_t *left;
    struct sym_t *ch;
    struct member_t *member;
    if (!node) return DT_INT;
    switch (node->type)
    {
        case ND_INT_LIT:

            node->dtype = DT_INT;
            return DT_INT;

        case ND_STR_LIT:

            if ((int)g_data + node->text_len + sizeof(int) > (int)g_data_base + src_buf_size)
            { printf("%d: data section buffer overflow\n", node->line); exit(-1); }
            node->operand = (int)g_data;
            k = 0;
            while (k < node->text_len) { *g_data++ = node->val[k]; ++k; }
            g_data = (char *)((int)g_data + sizeof(int) & -sizeof(int));
            node->dtype = DT_PTR;
            return DT_PTR;

        case ND_NEW:

            if (!node->type_sym || !node->type_sym->struct_name)
            { printf("%d: class '%s' is not defined\n", node->line, node->type_name ? node->type_name : "(anonymous)"); exit(-1); }
            t = node->type_sym->struct_name;
            if (!g_classes[t].make_sym)
            { printf("%d: '%s' is not a class, cannot use 'new'\n", node->line, node->type_name); exit(-1); }
            node->dtype = t + DT_PTR;
            return t + DT_PTR;

        case ND_IDENT:

            ch = node->sym;
            if (ch->id_kind == IDT_NUM)
            {
                node->type = ND_INT_LIT;
                node->operand = ch->addr;
                node->dtype = DT_INT;
                return DT_INT;
            }
            if (ch->id_kind == IDT_LOCAL)
            {
                node->flag = ld_local; node->operand = g_local_off - ch->addr;
            }else if (ch->id_kind == IDT_GLOBAL)
            {
                node->flag = ld_all; node->operand = ch->addr;
            }else if (ch->id_kind == IDT_FUNC)
            {
                node->flag = ld_fn;
                node->operand = 0;
                node->dtype = DT_FUNC;
                return DT_FUNC;
            }else if (ch->id_kind == IDT_SYS)
            {
                printf("%d: function name '%s' cannot be used as a variable\n", node->line, ch->str);
                exit(-1);
            }else
            {
                printf("%d: undefined variable '%s'\n", node->line, ch->str);
                exit(-1);
            }
            node->dtype = ch->dtype;
            return ch->dtype;

        case ND_CALL:

            ch = node->sym;
            if ((ch->id_kind == IDT_LOCAL || ch->id_kind == IDT_GLOBAL) && ch->dtype == DT_FUNC + DT_PTR)
            {
            left = node_new(ND_IDENT, ch->str);
            left->sym = ch;
            node_add_child(node, left);
            k = node->child_count - 1;
            while (k > 0) { node->child[k] = node->child[k - 1]; --k; }
            node->child[0] = left;
            node->type = ND_INDIRECT_CALL;
            node->operand = node->child_count - 1;
            return sem_expr(node);
            }
            k = 0;
            while (k < node->child_count) { sem_expr(node->child[k]); ++k; }
            ch = node->sym;
            if (ch->id_kind == IDT_FUNC && ch->is_defined && node->operand != ch->param_count)
            {
                printf("%d: function '%s' expects %d arguments, got %d\n", node->line, ch->str, ch->param_count, node->operand);
                exit(-1);
            }
            if (ch->id_kind == 0 || ch->id_kind == IDT_IDENT)
            {
                printf("%d: warning: '%s' is not declared, assuming an int return type\n", node->line, ch->str);
                ch->id_kind = IDT_FUNC;
            }else if (ch->id_kind != IDT_SYS && ch->id_kind != IDT_FUNC)
            {
                printf("%d: bad call, the function is not defined\n", node->line);
                exit(-1);
            }
            if (ch->id_kind == IDT_SYS && g_sys_argc[ch->addr] >= 0 && node->operand != g_sys_argc[ch->addr])
            {
                printf("%d: system function '%s' expects %d arguments, got %d\n", node->line, ch->str, g_sys_argc[ch->addr], node->operand);
                exit(-1);
            }
            node->dtype = ch->dtype;
            return ch->dtype;

        case ND_INDIRECT_CALL:

            t = sem_expr(node->child[0]);
            if (t != DT_FUNC && t != DT_FUNC + DT_PTR)
            { printf("%d: indirect call target is not a function pointer\n", node->line); exit(-1); }
            k = 1;
            while (k < node->child_count) { sem_expr(node->child[k]); ++k; }
            if (node->child_count - 1 > 255)
            { printf("%d: indirect call has more than 255 arguments\n", node->line); exit(-1); }
            left = node->child[0];
            if (left->type == ND_MEMBER && left->flag)
            {
                if (node->child_count > 255)
                { printf("%d: method has more than 255 parameters\n", node->line); exit(-1); }
                k = left->child[0]->dtype - DT_PTR;
                u = left->operand / sizeof(int);
                if (node->child_count - 1 != g_classes[k].method_slot[u].param_count)
                { printf("%d: method '%s' expects %d arguments, got %d\n", node->line, left->val, g_classes[k].method_slot[u].param_count, node->child_count - 1); exit(-1); }
                node->dtype = left->dtype;
                return node->dtype;
            }
            ch = ((void *)0);
            if (node->child[0]->type == ND_IDENT || node->child[0]->type == ND_MEMBER)
            ch = node->child[0]->sym;
            else if (node->child[0]->type == ND_UNARY && node->child[0]->operand == TK_STAR && node->child[0]->child[0]->type == ND_IDENT)
            ch = node->child[0]->child[0]->sym;
            if (ch && ch->fn_argc >= 0 && ch->fn_argc != node->child_count - 1)
            { printf("%d: function pointer '%s' expects %d arguments, got %d\n", node->line, ch->str, ch->fn_argc, node->child_count - 1); exit(-1); }
            node->dtype = ch ? ch->func_ret_type : DT_INT;
            return node->dtype;

        case ND_CAST:

            t = sem_type(node);
            sem_expr(node->child[0]);
            node->dtype = t;
            return t;

        case ND_SIZEOF:

            t = sem_type(node);
            if (t < DT_PTR && (node->syn_type == KW_STRUCT || node->syn_type == KW_STRUCT_CN || node->syn_type == KW_CLASS_CN || node->syn_type == KW_CLASS) && !g_member_list[t])
            { printf("%d: struct '%s' is not defined, cannot take its size\n", node->line, node->type_name ? node->type_name : "(anonymous)"); exit(-1); }
            node->type = ND_INT_LIT;
            node->operand = t >= DT_PTR ? sizeof(int) : g_dt_size[t];
            node->dtype = DT_INT;
            return DT_INT;

        case ND_UNARY:

            t = sem_expr(node->child[0]);
            if (node->operand == TK_STAR)
            {
                if (t > DT_INT) { t = t - DT_PTR; }
                else { printf("%d: invalid dereference\n", node->line); exit(-1); }
            }
            else if (node->operand == TK_AMP)
            {
                t = t + DT_PTR;
            }
            else if (node->operand == TK_INC || node->operand == TK_DEC)
            {
                node->dtype = t;
                return t;
            }
            else
            {
                t = DT_INT;
                if (node->operand == TK_PLUS) node->child[0]->dtype = DT_INT;
            }
            node->dtype = t;
            return t;

        case ND_BINARY:

            left = node->child[0];
            t = sem_expr(left);
            sem_expr(node->child[1]);
            if ((node->operand == TK_SLASH || node->operand == TK_PCT) && node->child[1]->type == ND_INT_LIT && !node->child[1]->operand)
            { printf("%d: division by zero\n", node->line); exit(-1); }
            if (node->operand == TK_ASSIGN || node->operand == TK_PLUS || node->operand == TK_MINUS)
            {
                node->dtype = t;
                return t;
            }
            node->dtype = DT_INT;
            return DT_INT;

        case ND_COND:

            sem_expr(node->child[0]);
            sem_expr(node->child[1]);
            u = sem_expr(node->child[2]);
            node->dtype = u;
            return u;

        case ND_MEMBER:

            t = sem_expr(node->child[0]);
            if (node->operand == TK_DOT) t = t + DT_PTR;
            if (t <= DT_PTR + DT_INT || t >= DT_PTR2)
            {
                printf("%d: member access on '%s' requires a struct type\n", node->line, node->val);
                exit(-1);
            }
            member = g_member_list[t - DT_PTR];
            while (member && member->member_sym != node->sym)
            {
                member = member->linked_struct;
            }
            if (!member)
            {
                k = t - DT_PTR;
                if (g_classes[k].method_count)
                {
                    u = 0;
                    while (u < g_classes[k].method_count)
                    {
                        if (g_classes[k].method_slot[u].name_sym == node->sym)
                        {
                            node->flag = u + 1;
                            node->operand = u * sizeof(int);
                            node->dtype = g_classes[k].method_slot[u].ret_type;
                            return DT_FUNC;
                        }
                        ++u;
                    }
                }
                printf("%d: struct has no member '%s'\n", node->line, node->val);
                exit(-1);
            }
            node->operand = member->offset_val;
            node->dtype = member->dtype;
            return member->dtype;

        case ND_INDEX:

            t = sem_expr(node->child[0]);
            sem_expr(node->child[1]);
            if (t < DT_PTR)
            {
                printf("%d: expected a pointer type\n", node->line);
                exit(-1);
            }
            node->dtype = t - DT_PTR;
            return t - DT_PTR;
        default : break;
    }
    printf("%d: unknown expression node %d\n", node->line, node->type);
    exit(-1);
    return 0;
}
void sem_stmt(struct node_t *node)
{
    int k;
    if (!node) return;
    switch (node->type)
    {
        case ND_BLOCK:

            k = 0;
            while (k < node->child_count) { sem_stmt(node->child[k]); ++k; }
            break;

        case ND_EXPR_STMT:

            sem_expr(node->child[0]);
            break;

        case ND_RETURN:

            if (node->child_count)
            {
            sem_expr(node->child[0]);
            if (g_cur_ret_type == DT_CHAR)
            { printf("%d: warning: a void function should not return a value\n", node->line); }
            }
            else if (g_cur_ret_type != DT_CHAR)
            { printf("%d: warning: a non-void function returns without a value\n", node->line); }
            break;

        case ND_IF:

            sem_expr(node->child[0]);
            sem_stmt(node->child[1]);
            if (node->child_count > 2) sem_stmt(node->child[2]);
            break;

        case ND_WHILE:

            sem_expr(node->child[0]);
            sem_stmt(node->child[1]);
            break;

        case ND_SWITCH:

            sem_expr(node->child[0]);
            sem_stmt(node->child[1]);
            break;

        case ND_CASE:

            sem_expr(node->child[0]);
            sem_stmt(node->child[1]);
            break;

        case ND_DEFAULT:

            sem_stmt(node->child[0]);
            break;

        case ND_LABEL:

            sem_stmt(node->child[0]);
            break;

        case ND_EMPTY:
        case ND_BREAK:
        case ND_GOTO:

            break;

        default:
            printf("%d: unknown statement node %d\n", node->line, node->type);
            exit(-1);
    }
}
void sem_struct_def(struct node_t *def)
{
    int idx, offset, k, member_type;
    struct member_t *member;
    struct node_t *decl;
    if (def->type_sym)
    {
        if (!def->type_sym->struct_name) def->type_sym->struct_name = g_next_dt++;
        idx = def->type_sym->struct_name;
    }else
    {
        idx = g_next_dt++;
    }
    if (idx >= DT_PTR)
    { printf("%d: too many structs (limit %d)\n", def->line, DT_PTR); exit(-1); }
    def->operand = idx;
    if (g_member_list[idx])
    {
        printf("%d: duplicate struct definition\n", def->line);
        exit(-1);
    }
    offset = 0;
    k = 0;
    while (k < def->child_count)
    {
        decl = def->child[k];
        member_type = sem_type(decl);
        if (member_type < DT_PTR && (decl->syn_type == KW_STRUCT || decl->syn_type == KW_STRUCT_CN || decl->syn_type == KW_CLASS_CN || decl->syn_type == KW_CLASS) && !g_member_list[member_type])
        { printf("%d: member '%s' has an undefined type\n", decl->line, decl->val); exit(-1); }
        member = malloc(sizeof(struct member_t));
        if (!member) { printf("out of memory: struct member '%s'\n", decl->val); exit(-1); }
        member->member_sym = decl->sym;
        member->offset_val = offset;
        member->dtype = member_type;
        decl->sym->fn_argc = decl->fn_argc;
        decl->sym->func_ret_type = sem_ret_type(decl);
        member->linked_struct = g_member_list[idx];
        g_member_list[idx] = member;
        offset = offset + (member_type >= DT_PTR ? sizeof(int) : g_dt_size[member_type]);
        offset = (offset + 3) & -4;
        ++k;
    }
    g_dt_size[idx] = offset;
}

void sem_class_def(struct node_t *def)
{
    int idx, parent_id, offset, k, i, member_type, method_count, slot, ret_type, tmp_code;
    struct member_t *member, *tail_member;
    struct node_t *decl, *method, *self_decl;
    struct sym_t *ch, *tmp_tail;
    char *name;

    if (!def->type_sym) { printf("%d: class definition needs a name\n", def->line); exit(-1); }
    if (!def->type_sym->struct_name) def->type_sym->struct_name = g_next_dt++;
    idx = def->type_sym->struct_name;
    if (idx >= DT_PTR)
    { printf("%d: too many structs (limit %d)\n", def->line, DT_PTR); exit(-1); }
    def->operand = idx;
    if (g_classes[idx].make_sym)
    { printf("%d: duplicate class definition\n", def->line); exit(-1); }
    parent_id = -1;
    if (def->parent_sym)
    {
    parent_id = def->parent_sym->struct_name;
    if (!parent_id || !g_classes[parent_id].make_sym)
    { printf("%d: parent class '%s' is not defined\n", def->line, def->parent_sym->str); exit(-1); }
    }
    offset = parent_id >= 0 ? g_dt_size[parent_id] : sizeof(int);
    k = 0;
    tail_member = ((void *)0);
    while (k < def->child_count)
    {
        decl = def->child[k];
        if (decl->type == ND_VAR_DECL)
        {
            member_type = sem_type(decl);
            if (member_type < DT_PTR && (decl->syn_type == KW_STRUCT || decl->syn_type == KW_STRUCT_CN || decl->syn_type == KW_CLASS_CN || decl->syn_type == KW_CLASS) && !g_member_list[member_type])
            { printf("%d: field '%s' has an undefined type\n", decl->line, decl->val); exit(-1); }
            member = malloc(sizeof(struct member_t));
            if (!member) { printf("out of memory: class field '%s'\n", decl->val); exit(-1); }
            member->member_sym = decl->sym;
            member->offset_val = offset;
            member->dtype = member_type;
            decl->sym->fn_argc = decl->fn_argc;
            decl->sym->func_ret_type = sem_ret_type(decl);
            member->linked_struct = g_member_list[idx];
            g_member_list[idx] = member;
            if (!tail_member) tail_member = member;
            offset = offset + (member_type >= DT_PTR ? sizeof(int) : g_dt_size[member_type]);
            offset = (offset + 3) & -4;
        }
        ++k;
    }
    if (tail_member) tail_member->linked_struct = parent_id >= 0 ? g_member_list[parent_id] : ((void *)0);
    else if (parent_id >= 0) g_member_list[idx] = g_member_list[parent_id];
    g_dt_size[idx] = offset;

    method_count = parent_id >= 0 ? g_classes[parent_id].method_count : 0;
    k = 0;
    while (k < def->child_count)
    {
        if (def->child[k]->type == ND_FUNC_DEF) ++method_count;
        ++k;
    }
    if (method_count)
    {
        g_classes[idx].method_slot = malloc(method_count * sizeof(struct method_t));
        if (!g_classes[idx].method_slot) { printf("out of memory: class method table\n"); exit(-1); }
    }
    i = 0;
    while (parent_id >= 0 && i < g_classes[parent_id].method_count)
    {
        g_classes[idx].method_slot[i].name_sym = g_classes[parent_id].method_slot[i].name_sym;
        g_classes[idx].method_slot[i].func_sym = g_classes[parent_id].method_slot[i].func_sym;
        g_classes[idx].method_slot[i].param_count = g_classes[parent_id].method_slot[i].param_count;
        g_classes[idx].method_slot[i].ret_type = g_classes[parent_id].method_slot[i].ret_type;
        ++i;
    }
    method_count = i;
    k = 0;
    while (k < def->child_count)
    {
        method = def->child[k];
        if (method->type == ND_FUNC_DEF)
        {
            ret_type = sem_ret_type(method) + method->ptr_depth * DT_PTR;
            i = 0;
            while (i < k)
            {
                if (def->child[i]->type == ND_FUNC_DEF && !strcmp(def->child[i]->val, method->val))
                { printf("%d: method '%s' is redefined (overloading is not supported)\n", method->line, method->val); exit(-1); }
                ++i;
            }
            member = g_member_list[idx];
            while (member)
            {
                if (!strcmp(member->member_sym->str, method->val))
                { printf("%d: method '%s' has the same name as a field\n", method->line, method->val); exit(-1); }
                member = member->linked_struct;
            }
            slot = -1;
            i = 0;
            while (i < method_count)
            {
                    if (!strcmp(g_classes[idx].method_slot[i].name_sym->str, method->val)) slot = i;
                ++i;
            }
            if (slot >= 0)
            {
            if (g_classes[idx].method_slot[slot].param_count != method->flag || g_classes[idx].method_slot[slot].ret_type != ret_type)
            { printf("%d: overriding method '%s' does not match the parent signature\n", method->line, method->val); exit(-1); }
            }
            else
            {
                slot = method_count;
                ++method_count;
                tmp_code = g_tok_code;
                tmp_tail = g_sym_tail;
                sym_add_token(method->val);
                g_classes[idx].method_slot[slot].name_sym = g_sym_tail;
                g_tok_code = tmp_code;
                g_sym_tail = tmp_tail;
            }
            g_classes[idx].method_slot[slot].func_sym = method->sym;
            g_classes[idx].method_slot[slot].param_count = method->flag;
            g_classes[idx].method_slot[slot].ret_type = ret_type;
        }
        ++k;
    }
    g_classes[idx].method_count = method_count;
    g_classes[idx].parent_id = parent_id;
    g_classes[idx].vtable_addr = (int)g_data;
    g_data = g_data + method_count * sizeof(int);

    name = malloc(strlen(def->type_name) + strlen(".ctor") + 1);
    if (!name) { printf("out of memory: constructor name\n"); exit(-1); }
    strcpy(name, def->type_name);
    strcat(name, ".ctor");
    tmp_code = g_tok_code;
    tmp_tail = g_sym_tail;
    sym_add_token(name);
    ch = g_sym_tail;
    g_tok_code = tmp_code;
    g_sym_tail = tmp_tail;
    free(name);
    ch->id_kind = IDT_FUNC;
    ch->is_defined = 1;
    ch->param_count = 0;
    ch->dtype = idx + DT_PTR;
    g_classes[idx].make_sym = ch;

    k = 0;
    while (k < def->child_count)
    {
        method = def->child[k];
        if (method->type == ND_FUNC_DEF)
        {
            self_decl = node_new(ND_VAR_DECL, "self");
            self_decl->sym = sym_self;
            self_decl->syn_type = KW_CLASS_CN;
            self_decl->type_sym = def->type_sym;
            self_decl->ptr_depth = 1;
            node_add_child(method->child[0], self_decl);
            method->flag = method->flag + 1;
            sem_func_def(method, sem_ret_type(method) + method->ptr_depth * DT_PTR);
        }
        ++k;
    }
}

void sem_enum_def(struct node_t *def)
{
    int k, val;
    struct node_t *member;
    val = 0;
    k = 0;
    while (k < def->child_count)
    {
        member = def->child[k];
        if (member->sym->id_kind != 0 && member->sym->id_kind != IDT_IDENT)
        { printf("%d: enum member '%s' is redefined\n", member->line, member->sym->str); exit(-1); }
        if (member->flag) val = member->operand;
        member->sym->id_kind = IDT_NUM;
        member->sym->dtype = DT_INT;
        member->sym->addr = val++;
        ++k;
    }
}
void sem_func_def(struct node_t *node, int ret_type)
{
    int param_off, k, type;
    struct node_t *decl_blk, *decl;
    struct sym_t *ch;
    ch = node->sym;
    if (ch->id_kind == IDT_GLOBAL || ch->id_kind == IDT_NUM || ch->id_kind == IDT_SYS)
    { printf("%d: function '%s' clashes with an existing variable/constant\n", node->line, ch->str); exit(-1); }
    if (ch->is_defined)
    {
        printf("%d: function '%s' is redefined\n", node->line, ch->str);
        exit(-1);
    }
    ch->id_kind = IDT_FUNC;
    ch->dtype = ret_type;
    ch->param_count = node->flag;
    ch->is_defined = 1;
    g_cur_ret_type = ret_type;
    decl_blk = node->child[0];
    param_off = 0;
    k = 0;
    while (k < node->flag)
    {
        decl = decl_blk->child[k];
        type = sem_type(decl);
        ch = decl->sym;
        if (ch->id_kind == IDT_LOCAL)
        {
            printf("%d: duplicate parameter definition\n", decl->line);
            exit(-1);
        }
        ch->id_type_bak = ch->id_kind;
        ch->id_kind = IDT_LOCAL;
        ch->dt_size_bak = ch->dtype;
        ch->dtype = type;
        ch->fn_argc = decl->fn_argc;
        ch->func_ret_type = sem_ret_type(decl);
        ch->addr_bak = ch->addr;
        ch->addr = param_off++;
        ++k;
    }
    g_local_off = ++param_off;
    node->off_base = g_local_off;
    while (k < decl_blk->child_count)
    {
        decl = decl_blk->child[k];
        type = sem_type(decl);
        ch = decl->sym;
        if (ch->id_kind == IDT_LOCAL)
        {
            printf("%d: duplicate local variable definition\n", decl->line);
            exit(-1);
        }
        ch->id_type_bak = ch->id_kind;
        ch->id_kind = IDT_LOCAL;
        ch->dt_size_bak = ch->dtype;
        ch->dtype = type;
        ch->fn_argc = decl->fn_argc;
        ch->func_ret_type = sem_ret_type(decl);
        ch->addr_bak = ch->addr;
        if (type == DT_UINT64)
        {
            ++param_off;
        }
        ch->addr = ++param_off;
        ++k;
    }
    node->operand = param_off - g_local_off;
    sem_stmt(node->child[1]);
    ch = g_symtab;
    while (ch->tok_id)
    {
    if (ch->id_kind == IDT_LOCAL)
    {
    ch->id_kind = ch->id_type_bak;
    ch->dtype = ch->dt_size_bak;
    ch->addr = ch->addr_bak;
    }
    ch = ch + 1;
    }
}
void sem_decl_group(struct node_t *grp)
{
    int base_type, k;
    struct node_t *subnode;
    struct sym_t *ch;
    base_type = DT_INT;
    k = 0;
    if (grp->child_count && grp->child[0]->type == ND_STRUCT_DEF)
    {
        sem_struct_def(grp->child[0]);
        base_type = grp->child[0]->operand;
        k = 1;
    }
    else if (grp->child_count && grp->child[0]->type == ND_CLASS_DEF)
    {
        sem_class_def(grp->child[0]);
        base_type = grp->child[0]->operand;
        k = 1;
    }
    else if (grp->child_count && grp->child[0]->type == ND_ENUM_DEF)
    {
        sem_enum_def(grp->child[0]);
        k = 1;
    }
    else if (grp->syn_type == KW_STRUCT || grp->syn_type == KW_STRUCT_CN || grp->syn_type == KW_CLASS_CN || grp->syn_type == KW_CLASS)
    {
        if (grp->type_sym)
        {
            if (!grp->type_sym->struct_name) grp->type_sym->struct_name = g_next_dt++;
            base_type = grp->type_sym->struct_name;
        }else
        {
            base_type = g_next_dt++;
        }
    }
    else if (grp->syn_type)
    {
        base_type = sem_base_type(grp->syn_type);
    }
    if (base_type >= DT_PTR)
    {
        printf("%d: too many structs (limit %d)\n", grp->line, DT_PTR);
        exit(-1);
    }
    while (k < grp->child_count)
    {
        subnode = grp->child[k];
        if (subnode->type == ND_GLOBAL_DECL)
        {
            if (subnode->sym->id_kind == IDT_GLOBAL || subnode->sym->id_kind == IDT_NUM || (subnode->sym->id_kind == IDT_FUNC && subnode->sym->is_defined))
            { printf("%d: '%s' is redefined\n", subnode->line, subnode->sym->str); exit(-1); }
            subnode->sym->id_kind = IDT_GLOBAL;
            subnode->sym->dtype = base_type + subnode->ptr_depth * DT_PTR;
            if (subnode->fn_argc != -1) subnode->sym->dtype = DT_FUNC + DT_PTR;
            subnode->sym->fn_argc = subnode->fn_argc;
            subnode->sym->func_ret_type = sem_ret_type(subnode);
            subnode->sym->addr = (int)g_data;
            g_data = g_data + (subnode->sym->dtype == DT_UINT64 ? 8 : sizeof(int));
        }
        else if (subnode->type == ND_FUNC_DEF)
        {
        sem_func_def(subnode, base_type + subnode->ptr_depth * DT_PTR);
        }
        else if (subnode->type == ND_FUNC_DECL)
        {
        ch = subnode->sym;
        if (ch->id_kind == IDT_GLOBAL || ch->id_kind == IDT_NUM || ch->id_kind == IDT_SYS)
        { printf("%d: function '%s' clashes with an existing variable/constant\n", subnode->line, ch->str); exit(-1); }
        if (ch->id_kind == IDT_FUNC && ch->is_defined)
        {
        if (ch->dtype != base_type + subnode->ptr_depth * DT_PTR || ch->param_count != subnode->child[0]->child_count)
        { printf("%d: forward declaration of '%s' does not match the definition\n", subnode->line, ch->str); exit(-1); }
        }else
        {
        ch->id_kind = IDT_FUNC;
        ch->dtype = base_type + subnode->ptr_depth * DT_PTR;
        ch->param_count = subnode->child[0]->child_count;
        }
        }

        ++k;
    }
}
void sem_analyze(struct node_t *program)
{
    int k;
    k = 0;
    while (k < program->child_count)
    {
        sem_decl_group(program->child[k]);
        ++k;
    }
}

void reg_addr_slot()
{
    int sl;
    if (g_addr_slot_count >= g_addr_slot_cap)
    {
        g_addr_slot_cap = g_addr_slot_cap ? g_addr_slot_cap * 2 : 256;
        g_addr_slot = realloc(g_addr_slot, g_addr_slot_cap * sizeof(int));
        if (!g_addr_slot) { printf("out of memory: growing the address slot table\n"); exit(-1); }
    }
    sl = ((int)g_code - (int)g_code_base) / sizeof(int);
    g_addr_slot[g_addr_slot_count] = sl;
    g_addr_slot_count = g_addr_slot_count + 1;
}

int is_lval(struct node_t *node)
{
    if (node->type == ND_CAST)
        return is_lval(node->child[0]);
    if (node->type == ND_UNARY && node->operand == TK_PLUS)
        return is_lval(node->child[0]);
    if (node->type == ND_UNARY && node->operand == TK_STAR)
        return 1;
    if (node->type == ND_IDENT || node->type == ND_MEMBER || node->type == ND_INDEX)
        return node->dtype <= DT_INT || node->dtype >= DT_PTR;
    return 0;
}

void gen_expr(struct node_t *node, int addr_of)
{
    int t, sz, arith;
    int *b;
    struct sym_t *sym;
    struct patch_t *patch_pt;
    struct node_t *left, *right;

    if (!node) return;
    if (g_code > g_code_base + src_buf_size / 4 - 1024)
    { printf("%d: code section buffer overflow\n", node->line); exit(-1); }
    arith = node->operand;
    switch (node->type)
    {
        case ND_INT_LIT:
        case ND_STR_LIT:

            *++g_code = ld_all;
            *++g_code = node->operand;
            if (node->type == ND_STR_LIT) reg_addr_slot();
            break;

        case ND_IDENT:

            *++g_code = node->flag;
            *++g_code = node->operand;
            if (node->flag == ld_all) reg_addr_slot();
            if (node->flag == ld_fn)
            {
                patch_pt = malloc(sizeof(struct patch_t));
                if (!patch_pt) { printf("out of memory: function address patch point '%s'\n", node->sym->str); exit(-1); }
                patch_pt->addr = g_code;
                patch_pt->func_ident = node->sym;
                patch_pt->line = node->line;
                patch_pt->next_pending_ref = g_func_patches;
                g_func_patches = patch_pt;
            }
            if (!addr_of)
            emit_load(node->dtype);
            break;

        case ND_CALL:

            t = 0;
            while (t < node->child_count)
            {
            gen_expr(node->child[t], 0);
            *++g_code = op_push;
            ++t;
            }
            sym = node->sym;
            if (sym->id_kind == IDT_SYS)
            {
            *++g_code = sym->addr;
            }
            else if (sym->addr)
            {
            *++g_code = jmp_sub;
            *++g_code = sym->addr;
            }else
            {
            *++g_code = jmp_sub;
            patch_pt = malloc(sizeof(struct patch_t));
            if (!patch_pt) { printf("out of memory: function patch point '%s'\n", sym->str); exit(-1); }
            patch_pt->addr = ++g_code;
            patch_pt->func_ident = sym;
            patch_pt->next_pending_ref = g_func_patches;
            g_func_patches = patch_pt;
            *patch_pt->addr = 0;
            }
            if (node->child_count)
            {
            *++g_code = stack_skip;
            *++g_code = node->child_count;
            }
            break;

        case ND_INDIRECT_CALL:

            left = node->child[0];
            if (left->type == ND_MEMBER && left->flag)
            {
                t = 1;
                while (t < node->child_count)
                {
                    gen_expr(node->child[t], 0);
                    *++g_code = op_push;
                    ++t;
                }
                gen_expr(left->child[0], 0);
                *++g_code = op_push;
                *++g_code = ld_int;
                if (left->operand)
                {
                    *++g_code = op_push;
                    *++g_code = ld_all;
                    *++g_code = left->operand;
                    *++g_code = op_add;
                }
                *++g_code = ld_int;
                *++g_code = jmp_acc;
                *++g_code = node->child_count;
                *++g_code = stack_skip;
                *++g_code = node->child_count;
                break;
            }
            t = 1;
            while (t < node->child_count)
            {
                gen_expr(node->child[t], 0);
                *++g_code = op_push;
                ++t;
            }
            gen_expr(node->child[0], 0);
            *++g_code = jmp_acc;
            *++g_code = node->child_count - 1;
            if (node->child_count > 1)
            {
                *++g_code = stack_skip;
                *++g_code = node->child_count - 1;
            }
            break;

            case ND_NEW:

            *++g_code = jmp_sub;
            sym = g_classes[node->type_sym->struct_name].make_sym;
            if (sym->addr)
            {
            *++g_code = sym->addr;
            }else
            {
            patch_pt = malloc(sizeof(struct patch_t));
            if (!patch_pt) { printf("out of memory: constructor patch point '%s'\n", sym->str); exit(-1); }
            patch_pt->addr = ++g_code;
            patch_pt->func_ident = sym;
            patch_pt->line = node->line;
            patch_pt->next_pending_ref = g_func_patches;
            g_func_patches = patch_pt;
            *patch_pt->addr = 0;
            }
            break;

        case ND_CAST:

            gen_expr(node->child[0], addr_of);
            break;

        case ND_UNARY:

            switch (arith)
            {
                case TK_STAR:

                    gen_expr(node->child[0], 0);
                    if (!addr_of) emit_load(node->dtype);
                    break;

                case TK_AMP:

                    gen_expr(node->child[0], 1);
                    break;

                case '!':

                    gen_expr(node->child[0], 0);
                    *++g_code = op_push; *++g_code = ld_all; *++g_code = 0; *++g_code = op_eq;
                    break;

                case '~':

                    gen_expr(node->child[0], 0);
                    *++g_code = op_push; *++g_code = ld_all; *++g_code = -1; *++g_code = op_bxor;
                    break;

                case TK_PLUS:

                    gen_expr(node->child[0], addr_of);
                    break;

                case TK_MINUS:

                    *++g_code = ld_all; *++g_code = -1; *++g_code = op_push;
                    gen_expr(node->child[0], 0);
                    *++g_code = op_mul;
                    break;

                case TK_INC:
                case TK_DEC:

                    left = node->child[0];
                    if (!is_lval(left))
                    {
                        printf("%d: invalid lvalue in an increment/decrement\n", node->line);
                        exit(-1);
                    }
                    sz = elem_size(left->dtype);
                    gen_expr(left, 1);
                    *++g_code = op_push;
                    emit_load(left->dtype);
                    *++g_code = op_push;
                    *++g_code = ld_all;
                    *++g_code = sz;
                    *++g_code = (arith == TK_INC) ? op_add : op_sub;
                    emit_store(left->dtype);

                    if (node->flag)
                    {
                        *++g_code = op_push; *++g_code = ld_all; *++g_code = sz;
                        *++g_code = (arith == TK_INC) ? op_sub : op_add;
                    }
                    break;

                default: printf("%d: unknown unary operator %d\n", node->line, arith);exit(-1);
            }
            break;

        case ND_BINARY:

            left = node->child[0];
            right = node->child[1];
            if (arith == TK_ASSIGN)
            {
            if (!is_lval(left))
            {
            printf("%d: invalid lvalue in an assignment\n", node->line);
            exit(-1);
            }
            gen_expr(left, 1);
            *++g_code = op_push;
            gen_expr(right, 0);
            emit_store(left->dtype);
            break;
            }
            gen_expr(left, 0);
            if (arith == TK_OR)
            {
            *++g_code = jmp_nz;
            b = ++g_code;
            gen_expr(right, 0);
            *b = (int)(g_code + 1);
            break;
            }
            if (arith == TK_AND)
            {
            *++g_code = jmp_zero;
            b = ++g_code;
            gen_expr(right, 0);
            *b = (int)(g_code + 1);
            break;
            }
            *++g_code = op_push;
            gen_expr(right, 0);
            if (arith == TK_PLUS)
            {
                sz = elem_size(left->dtype);
                if (sz > 1)
                {
                    *++g_code = op_push;
                    *++g_code = ld_all;
                    *++g_code = sz;
                    *++g_code = op_mul;
                }
                *++g_code = op_add;
                break;
            }
            if (arith == TK_MINUS)
            {
                sz = elem_size(left->dtype);
                if (left->dtype == right->dtype && sz > 1)
                {
                    *++g_code = op_sub;
                    *++g_code = op_push;
                    *++g_code = ld_all;
                    *++g_code = sz;
                    *++g_code = op_div;
                }else if (sz > 1)
                {
                    *++g_code = op_push;
                    *++g_code = ld_all;
                    *++g_code = sz;
                    *++g_code = op_mul;
                    *++g_code = op_sub;
                }else
                {
                    *++g_code = op_sub;
                }
                break;
            }
            *++g_code = op_bor + (arith - TK_PIPE);
            break;

        case ND_COND:

            gen_expr(node->child[0], 0);
            *++g_code = jmp_zero;
            b = ++g_code;
            gen_expr(node->child[1], addr_of);
            *b = (int)(g_code + 3);
            *++g_code = jmp;
            b = ++g_code;
            gen_expr(node->child[2], addr_of);
            *b = (int)(g_code + 1);
            break;

        case ND_MEMBER:

            if (node->flag)
            { printf("%d: method '%s' can only be used as a call target\n", node->line, node->val); exit(-1); }
            gen_expr(node->child[0], 0);
            if (node->operand)
            {
                *++g_code = op_push;
                *++g_code = ld_all;
                *++g_code = node->operand;
                *++g_code = op_add;
            }
            if (!addr_of)
            emit_load(node->dtype);
            break;

        case ND_INDEX:

            gen_expr(node->child[0], 0);
            *++g_code = op_push;
            gen_expr(node->child[1], 0);
            sz = elem_size(node->child[0]->dtype);
            if (sz > 1)
            {
                *++g_code = op_push;
                *++g_code = ld_all;
                *++g_code = sz;
                *++g_code = op_mul;
            }
            *++g_code = op_add;
            if (!addr_of)
            emit_load(node->dtype);
            break;

        default: printf("%d: unknown expression node %d\n", node->line, node->type);exit(-1);
    }
}

void gen_stmt(struct node_t *node)
{
    int *a, *b, *d, k, i, *jmp_addr, old_case_count;
    struct label_t *label;
    struct label_patch_t *label_patch,*label_fwd_patch,*tmp_patch;

    if (!node) return;
    if (g_code > g_code_base + src_buf_size / 4 - 1024){printf("%d: code section buffer overflow\n", node->line);exit(-1);}
    if (g_data > g_data_base + src_buf_size - 4096){printf("%d: data section buffer overflow\n", node->line);exit(-1);}
    switch (node->type)
    {
        case ND_FUNC_DEF:

            node->sym->addr = (int)(g_code + 1);
            *++g_code = enter_sub;
            *++g_code = node->operand;
            gen_stmt(node->child[1]);
            *++g_code = exit_sub;
            break;

        case ND_BLOCK:

            k = 0;
            while (k < node->child_count){gen_stmt(node->child[k]); ++k;}
            break;

        case ND_EXPR_STMT:

            gen_expr(node->child[0], 0);
            break;

        case ND_EMPTY:

            break;

        case ND_IF:

            gen_expr(node->child[0], 0);
            *++g_code = jmp_zero;
            b = ++g_code;
            gen_stmt(node->child[1]);
            if (node->child_count > 2)
            {
            *b = (int)(g_code + 3);
            *++g_code = jmp;
            b = ++g_code;
            gen_stmt(node->child[2]);
            }
            *b = (int)(g_code + 1);
            break;

        case ND_WHILE:

            a = g_code + 1;
            gen_expr(node->child[0], 0);
            *++g_code = jmp_zero;
            b = ++g_code;
            g_break_depth = g_break_depth + 1;
            gen_stmt(node->child[1]);
            g_break_depth = g_break_depth - 1;
            *++g_code = jmp;
            *++g_code = (int)a;
            *b = (int)(g_code + 1);
            break;

        case ND_SWITCH:

            gen_expr(node->child[0], 0);
            a = g_case_patches;
            *++g_code = jmp;
            g_case_patches = ++g_code;
            b = g_break_patches;
            d = g_default_patches;
            g_break_patches = g_default_patches = 0;
            old_case_count = g_case_count;
            g_case_count = 0;
            g_break_depth = g_break_depth + 1;
            gen_stmt(node->child[1]);
            g_break_depth = g_break_depth - 1;
            g_case_count = old_case_count;
            *g_case_patches = g_default_patches ? (int)g_default_patches : (int)(g_code + 1);
            g_case_patches = a;

            while (g_break_patches)
                    {
                            a = (int *)*g_break_patches;
                    *g_break_patches = (int)(g_code + 1);
                    g_break_patches = a;
                    }

            g_break_patches = b;
            g_default_patches = d;
            break;

        case ND_CASE:

            if (!g_case_patches) { printf("%d: 'case' outside of a 'switch'\n", node->line); exit(-1); }
            *++g_code = jmp; ++g_code;
            *g_code = (int)(g_code + 7);
            *++g_code = op_push;
            i = *g_case_patches;
            *g_case_patches = (int)g_code;
            gen_expr(node->child[0], 0);
            if (g_code[-1] != ld_all)
            {
            printf("%d: invalid 'case' constant\n", node->line);
            exit(-1);
            }
            *g_code = *g_code - i;
            if (g_case_count && !*g_code)
            { printf("%d: duplicate 'case' constant\n", node->line); exit(-1); }
            g_case_count = g_case_count + 1;
            *++g_code = op_sub;
            *++g_code = jmp_nz;
            g_case_patches = ++g_code;
            *g_code = i + g_code[-3];
            gen_stmt(node->child[1]);
            break;

        case ND_BREAK:

            if (g_break_depth <= 0) { printf("%d: 'break' outside of a loop or 'switch'\n", node->line); exit(-1); }
            *++g_code = jmp;
            *++g_code = (int)g_break_patches;
            g_break_patches = g_code;
            break;

        case ND_DEFAULT:

            if (!g_case_patches) { printf("%d: 'default' outside of a 'switch'\n", node->line); exit(-1); }
            g_default_patches = g_code + 1;
            gen_stmt(node->child[0]);
            break;

        case ND_GOTO:

            label = find_label(node->val);
            if (!label)
            {
                label = add_label(node->val);
            }
            *++g_code = jmp;
            jmp_addr = ++g_code;
            *jmp_addr = 0;
            if (label->is_defined)
            {
                *jmp_addr = label->target_addr;
            }
            else {
                label_patch = malloc(sizeof(struct label_patch_t));
                if (!label_patch) { printf("out of memory: label patch point '%s'\n", node->val); exit(-1); }
                label_patch->addr = jmp_addr;
                label_patch->line = node->line;
                label_patch->next_patch = label->pending_patches;
                label->pending_patches = label_patch;
            }
            break;

        case ND_LABEL:

            label = find_label(node->val);
            if (!label)
            {
                label = add_label(node->val);
            }
            if (label->is_defined)
            {
                printf("%d: duplicate label '%s'\n", node->line, node->val);
                exit(-1);
            }
            label->is_defined = 1;
            label->target_addr = (int)(g_code + 1);
            label_fwd_patch = label->pending_patches;
            while (label_fwd_patch)
            {
                *(label_fwd_patch->addr) = label->target_addr; tmp_patch = label_fwd_patch;
                label_fwd_patch = label_fwd_patch->next_patch; free(tmp_patch);
            }
            label->pending_patches = ((void *)0);
            gen_stmt(node->child[0]);
            break;

        case ND_RETURN:

            if (node->child_count)
            gen_expr(node->child[0], 0);
            *++g_code = exit_sub;
            break;

        default:
            printf("%d: unknown statement node %d\n", node->line, node->type);
            exit(-1);
    }
}

void gen_vm_code(struct node_t *program_node)
{
    int k, j, m, i;
    struct node_t *grp, *subnode;
    struct patch_t *patch_pt;
    k = 0;
    while (k < program_node->child_count)
    {
        grp = program_node->child[k];
        j = 0;
        while (j < grp->child_count)
        {
            subnode = grp->child[j];
            if (subnode->type == ND_FUNC_DEF) gen_stmt(subnode);
            else if (subnode->type == ND_CLASS_DEF)
            {
                m = 0;
                while (m < subnode->child_count)
                {
                    if (subnode->child[m]->type == ND_FUNC_DEF) gen_stmt(subnode->child[m]);
                    ++m;
                }
            }
            ++j;
        }
        ++k;
    }

    k = DT_FUNC + 1;
    while (k < g_next_dt)
        {
            if (g_classes[k].make_sym)
            {
                if (g_code > g_code_base + src_buf_size / 4 - 1024)
                { printf("code section buffer overflow (class constructor)\n"); exit(-1); }
                g_classes[k].make_sym->addr = (int)(g_code + 1);
                i = 0;
                while (i < g_classes[k].method_count)
                {
                    *++g_code = ld_all;
                    *++g_code = g_classes[k].vtable_addr + i * sizeof(int);
                    reg_addr_slot();
                    *++g_code = op_push;
                    *++g_code = ld_fn;
                    patch_pt = malloc(sizeof(struct patch_t));
                    if (!patch_pt) { printf("out of memory: vtable patch point\n"); exit(-1); }
                    patch_pt->addr = ++g_code;
                    patch_pt->func_ident = g_classes[k].method_slot[i].func_sym;
                    patch_pt->line = 0;
                    patch_pt->next_pending_ref = g_func_patches;
                    g_func_patches = patch_pt;
                    *patch_pt->addr = 0;
                    *++g_code = st_int;
                    ++i;
                }
                *++g_code = enter_sub;
                *++g_code = 1;
                *++g_code = ld_local;
                *++g_code = -1;
                *++g_code = op_push;
                *++g_code = ld_all;
                *++g_code = g_dt_size[k];
                *++g_code = op_push;
                *++g_code = MALC;
                *++g_code = stack_skip;
                *++g_code = 1;
                *++g_code = st_int;
                *++g_code = ld_local;
                *++g_code = -1;
                *++g_code = ld_int;
                *++g_code = op_push;
                *++g_code = ld_all;
                *++g_code = g_classes[k].vtable_addr;
                reg_addr_slot();
                *++g_code = st_int;
                *++g_code = ld_local;
                *++g_code = -1;
                *++g_code = ld_int;
                *++g_code = exit_sub;
            }
            ++k;
        }
    patch_label();
    g_sym_tail = g_symtab;
    while (g_sym_tail->tok_id)
    {
        if (g_sym_tail->id_kind == IDT_FUNC && !g_sym_tail->is_defined && g_sym_tail->addr == 0)
        {
            printf("error: function '%s' is declared but not defined\n", g_sym_tail->str);
            exit(-1);
        }
        g_sym_tail = g_sym_tail + 1;
    }
}

void parse_program()
{
    struct node_t *grp, *decl, *param_blk, *body_blk, *func_node, *tmpl;
    struct sym_t *cur_ident;
    int star_count, param_count, legacy_type;
    legacy_type = 0;
    while (g_tok_code)
    {
        grp = node_new(ND_DECL_GROUP, "");
        parse_toplevel(grp);
        if (!grp->syn_type && legacy_type)
        {
            grp->syn_type = legacy_type;
            if ((legacy_type == KW_STRUCT || legacy_type == KW_STRUCT_CN) && g_tok_code == IDT_IDENT)
            {
                grp->type_sym = g_sym_tail;
                grp->type_name = g_sym_tail->str;
                lex_next();
            }
        }
        node_add_child(g_ast, grp);
        if (!grp->syn_type && g_tok_code == IDT_IDENT)
        { printf("%d: missing a type specifier\n", g_line); exit(-1); }
        while (g_tok_code != ';' && g_tok_code != '}')
        {
            star_count = 0;
            while (g_tok_code == TK_STAR)
            {
                lex_next();
                star_count = star_count + 1;
            }
            if (g_tok_code == '(')
            {
                decl = node_new(ND_GLOBAL_DECL, "");
                decl->syn_type = grp->syn_type;
                decl->type_name = grp->type_name;
                decl->type_sym = grp->type_sym;
                decl->ptr_depth = star_count;
                parse_fptr_decl(decl);
                node_add_child(grp, decl);
                if (g_tok_code == ',') lex_next();
                else if (g_tok_code != ';' && g_tok_code != '}')
                { printf("%d: expected ',' between global declarations\n", g_line); exit(-1); }
                goto end_global_decl;
            }
            if (g_tok_code != IDT_IDENT)
            {
                printf("%s line %d: bad global declaration\n", g_src_name, g_line);
                exit(-1);
            }
            cur_ident = g_sym_tail;
            lex_next();
            if (g_tok_code == '(')
            {
                param_blk = parse_func_params();
                param_count = param_blk->child_count;
                if (g_tok_code == ';')
                {
                    decl = node_new(ND_FUNC_DECL, cur_ident->str);
                    decl->sym = cur_ident;
                    decl->ptr_depth = star_count;
                    node_add_child(decl, param_blk);
                    node_add_child(grp, decl);
                    lex_next();
                    goto next_decl;
                }else if (g_tok_code == '{')
                {
                    lex_next();
                    while (is_type_token(g_tok_code))
                    {
                        tmpl = node_new(ND_VAR_DECL, "");
                        parse_type_name(tmpl);
                        if ((tmpl->syn_type == KW_STRUCT || tmpl->syn_type == KW_STRUCT_CN || tmpl->syn_type == KW_CLASS_CN || tmpl->syn_type == KW_CLASS) && !tmpl->type_sym)
                        {
                            printf("%d: bad struct declaration\n", g_line);
                            exit(-1);
                        }
                        while (g_tok_code != ';')
                        {
                            decl = node_new(ND_VAR_DECL, "");
                            decl->syn_type = tmpl->syn_type;
                            decl->type_name = tmpl->type_name;
                            decl->type_sym = tmpl->type_sym;
                            while (g_tok_code == TK_STAR)
                            {
                                lex_next();
                                decl->ptr_depth = decl->ptr_depth + 1;
                            }
                            if (g_tok_code == '(')
                            {
                                parse_fptr_decl(decl);
                            }else
                            {
                                if (g_tok_code != IDT_IDENT)
                                {
                                    printf("%d: bad local variable declaration\n", g_line);
                                    exit(-1);
                                }
                                decl->sym = g_sym_tail;
                                decl->val = g_sym_tail->str;
                                lex_next();
                            }
                            node_add_child(param_blk, decl);
                            if (g_tok_code == ',')
                            lex_next();
                            else if (g_tok_code != ';')
                            { printf("%d: expected ',' between local variables\n", g_line); exit(-1); }
                        }
                        lex_next();
                    }
                    body_blk = node_new(ND_BLOCK, "");
                    while (g_tok_code != '}')
                    {
                        if (!g_tok_code) { printf("%d: function body not closed, expected '}'\n", g_line); exit(-1); }
                        node_add_child(body_blk, parse_stmt());
                    }
                    func_node = node_new(ND_FUNC_DEF, cur_ident->str);
                    func_node->sym = cur_ident;
                    func_node->ptr_depth = star_count;
                    func_node->flag = param_count;
                    node_add_child(func_node, param_blk);
                    node_add_child(func_node, body_blk);
                    node_add_child(grp, func_node);
                    lex_next();
                    goto next_decl;
                }
                else { printf("%d: expected ';' after a declaration, or '{' for a definition\n", g_line); exit(-1); }
            }else
            {
                decl = node_new(ND_GLOBAL_DECL, cur_ident->str);
                decl->sym = cur_ident;
                decl->ptr_depth = star_count;
                node_add_child(grp, decl);
                if (g_tok_code == ',') lex_next();
                else if (g_tok_code != ';' && g_tok_code != '}')
                { printf("%d: expected ',' between global declarations\n", g_line); exit(-1); }
            }
            end_global_decl:
            ;
        }
        next_decl:
        legacy_type = 0;
        if (is_type_token(g_tok_code))
        {
            if (g_tok_code != KW_STRUCT && g_tok_code != KW_STRUCT_CN && g_tok_code != KW_CLASS_CN && g_tok_code != KW_CLASS)
            {
                legacy_type = g_tok_code;
                lex_next();
            }
        }
        else
        {
            lex_next();
        }
    }
}

int run()
{
    int cur_ins , ins_count , acc , *base_addr;
    ins_count = 0;
    base_addr = g_stack_top;
    while (1)
    {
        cur_ins = *g_next_ins++; ++ins_count;
        if (g_print_ins)
        {
            if (cur_ins >= ld_local && cur_ins <= jmp_acc)
            printf("%d> %s", ins_count,g_opname[cur_ins]);
            else
            printf("%d> ?%d", ins_count, cur_ins);
            if (cur_ins <= stack_skip || cur_ins == ld_fn || cur_ins == jmp_acc)
            printf(" %d\n", *g_next_ins);
            else
            printf("\n");
        }
        switch (cur_ins)
        {
            case ld_local: acc = (int)(base_addr + *g_next_ins++); break;
            case ld_all: case ld_fn: acc = *g_next_ins++; break;
            case jmp: g_next_ins = (int *)*g_next_ins; break;
            case jmp_sub: *--g_stack_top = (int)(g_next_ins + 1); g_next_ins = (int *)*g_next_ins; break;
            case jmp_acc:
                if (!acc || (acc & 3)) { printf("runtime error: illegal function pointer %d\n", acc); return -1; }
                *--g_stack_top = (int)(g_next_ins + 1);
                g_next_ins = (int *)acc;
                break;
            case jmp_zero:  g_next_ins = acc ? g_next_ins + 1 : (int *)*g_next_ins; break;
            case jmp_nz: g_next_ins = acc ? (int *)*g_next_ins : g_next_ins + 1; break;
            case enter_sub: *--g_stack_top = (int)base_addr; base_addr = g_stack_top; g_stack_top = g_stack_top - *g_next_ins++; break;
            case stack_skip: g_stack_top = g_stack_top + *g_next_ins++; break;
            case exit_sub: g_stack_top = base_addr; base_addr = (int *)*g_stack_top++; g_next_ins = (int *)*g_stack_top++; break;
            case ld_int:  acc = *(int *)acc; break;
            case ld8:  acc = *(uint8_t *)acc; break;
            case ld16:  acc = *(uint16_t *)acc; break;
            case ld32:  acc = *(uint32_t *)acc; break;
            case ld64:  acc = *(uint64_t *)acc; break;
            case ld_ch:  acc = *(char *)acc; break;
            case st_int:  *(int *)*g_stack_top++ = acc; break;
            case st8:  *(uint8_t *)*g_stack_top++ = acc; break;
            case st16:  *(uint16_t *)*g_stack_top++ = acc; break;
            case st32:  *(uint32_t *)*g_stack_top++ = acc; break;
            case st64:  *(uint64_t *)*g_stack_top++ = acc; break;
            case st_ch:  acc = *(char *)*g_stack_top++ = acc; break;
            case op_push: *--g_stack_top = acc; break;

            case op_bor:  acc = *g_stack_top++ |  acc; break;  case op_bxor: acc = *g_stack_top++ ^  acc; break;
            case op_band: acc = *g_stack_top++ &  acc; break;   case op_eq:  acc = *g_stack_top++ == acc; break;
            case op_ne:  acc = *g_stack_top++ != acc; break;  case op_lt:  acc = *g_stack_top++ <  acc; break;
            case op_gt:  acc = *g_stack_top++ >  acc; break;  case op_le:  acc = *g_stack_top++ <= acc; break;
            case op_ge:  acc = *g_stack_top++ >= acc; break;  case op_shl: acc = *g_stack_top++ << acc; break;
            case op_shr: acc = *g_stack_top++ >> acc; break;   case op_add: acc = *g_stack_top++ +  acc; break;
            case op_sub: acc = *g_stack_top++ -  acc; break;   case op_mul: acc = *g_stack_top++ *  acc; break;
            case op_div: if (!acc) { printf("runtime error: division by zero\n"); return -1; } acc = *g_stack_top++ /  acc; break;
            case op_mod: if (!acc) { printf("runtime error: division by zero\n"); return -1; } acc = *g_stack_top++ %  acc; break;

            case OPEN: acc = open((char *)g_stack_top[2], g_stack_top[1], *g_stack_top); break;
            case READ: acc = read(g_stack_top[2], (char *)g_stack_top[1], *g_stack_top); break;
            case CREA: acc = creat((char *)g_stack_top[1], *g_stack_top); break;
            case WRIT: acc = write(g_stack_top[2], (char *)g_stack_top[1], *g_stack_top); break;
            case LSEE: acc = lseek(g_stack_top[2], g_stack_top[1], *g_stack_top); break;
            case CLOS: acc = close(*g_stack_top); break;

            case FOPE: acc = fopen((char *)g_stack_top[1], (char *)*g_stack_top); break;
            case FWRI: acc = fwrite((char *)g_stack_top[3], g_stack_top[2], g_stack_top[1], (struct FILE *)g_stack_top[0]); break;
            case FREA: acc = fread((char *)g_stack_top[3], g_stack_top[2], g_stack_top[1], (struct FILE *)g_stack_top[0]); break;
            case FCLO: acc = fclose((struct FILE *)*g_stack_top); break;
            case STRL: acc = strlen((char *)*g_stack_top); break;
            case PRTF: g_stack_top_bak = g_stack_top + g_next_ins[1]; acc = printf((char *)g_stack_top_bak[-1], g_stack_top_bak[-2], g_stack_top_bak[-3], g_stack_top_bak[-4], g_stack_top_bak[-5], g_stack_top_bak[-6]); break;
            case MALC: acc = (int)malloc(*g_stack_top); break;
            case MSET: acc = (int)memset((char *)g_stack_top[2], g_stack_top[1], *g_stack_top); break;
            case MCMP: acc = memcmp((char *)g_stack_top[2], (char *)g_stack_top[1], *g_stack_top); break;
            case REAL: acc = (int)realloc((void *)g_stack_top[1], *g_stack_top); break;
            case FREE: free((void *)*g_stack_top); acc = 0; break;
            case MCPY: acc = (int)memcpy((void *)g_stack_top[2], (void *)g_stack_top[1], (int)*g_stack_top); break;
            case SCPY: acc = (int)strcpy((char *)g_stack_top[1], (char *)*g_stack_top); break;
            case SNCP: acc = (int)strncpy((char *)g_stack_top[2], (char *)g_stack_top[1], (int)*g_stack_top);break;
            case SCMP: acc = strcmp((char *)g_stack_top[1], (char *)*g_stack_top); break;
            case SNCM: acc = strncmp((char *)g_stack_top[2], (char *)g_stack_top[1], (int)*g_stack_top); break;
            case SCAT: acc = (int)strcat((char *)g_stack_top[1], (char *)*g_stack_top); break;
            case SRCH: acc = (int)strrchr((char *)g_stack_top[1], *g_stack_top); break;
            case SCHR: acc = (int)strchr((char *)g_stack_top[1], *g_stack_top); break;
            case SDUP: acc = (int)strdup((char *)*g_stack_top); break;
            case EXIT:  if (g_print_ins)printf("exit(%d) instruction count = %d\n", *g_stack_top, ins_count); return *g_stack_top;
            case GETK: acc = _getch(); break;
            case HBIT: acc = _kbhit(); break;
            case CLRS: acc = system((char *)*g_stack_top); break;
            default:
            printf("unknown instruction = %d! instruction count = %d\n", cur_ins, ins_count);
            return -1;
        }
    }
    return 0;
}

void lk_w8(int b)
{
    if(lk_mcode_len >= lk_mcode_cap)
    {
        lk_mcode_cap = lk_mcode_cap * 2;
        lk_mcode = realloc(lk_mcode, lk_mcode_cap);
        if (!lk_mcode) { printf("linker: failed to grow the machine code buffer\n"); exit(-1); }
    }
    lk_mcode[lk_mcode_len++] = (uint8_t)b;
}

void lk_w4(int v)
{
    lk_w8(v);
    lk_w8(v >> 8);
    lk_w8(v >> 16);
    lk_w8(v >> 24);
}
void lk_w16(uint8_t *p, int o, int v)
{
    p[o] = v;
    p[o + 1] = v >> 8;
}
void lk_w32(uint8_t *p, int o, uint32_t v)
{
    p[o] = v;
    p[o + 1] = v >> 8;
    p[o + 2] = v >> 16;
    p[o + 3] = v >> 24;
}
void lk_patch(int type, int target)
{
    struct lk_patch_item_t *item;
    item = malloc(sizeof(struct lk_patch_item_t));
    if (!item) { printf("linker: out of memory (patch item)\n"); exit(-1); }
    item->pos = lk_mcode_len; item->type = type;
    item->target = target;
    item->next = lk_patch_list;
    lk_patch_list = item;
    lk_w4(0);
}
void lk_reloc_rec(int rva)
{
    if (lk_reloc_count >= lk_reloc_cap)
    {
        lk_reloc_cap = lk_reloc_cap ? lk_reloc_cap * 2 : 256;
        lk_reloc = realloc(lk_reloc, lk_reloc_cap * sizeof(int));
        if (!lk_reloc) { printf("linker: failed to grow the relocation table\n"); exit(-1); }
    }
    lk_reloc[lk_reloc_count++] = rva;
}

char *lk_imp_name(int seq)
{
    if (seq < lk_sys_count)
    return lk_sys_name[seq];
    if (seq == lk_getmainargs)
    return "__getmainargs";
    return "__set_app_type";
}
void lk_call_iat(int seq)
{
    lk_imp_use[seq] = 1;
    lk_w8(0xFF); lk_w8(0x15);
    lk_patch(lk_patch_iat, seq);
}

void lk_push_imm(int val)
{
    lk_w8(0x6A);
    lk_w8(val);
}
void lk_push_reg(int reg)
{
    lk_w8(0x50 + reg);
}
void lk_reg_move(int target, int src)
{
    lk_w8(0x89);
    lk_w8(0xC0 | (src << 3) | target);
}
void lk_and_imm(int reg, int val)
{
    lk_w8(0x83);
    lk_w8(0xE0 + reg);
    lk_w8(val);
}
void lk_adj_sp(int nbytes)
{
    if (nbytes < -127 || nbytes > 127) { printf("linker: stack adjustment %d exceeds the imm8 range\n", nbytes); exit(-1); }
    lk_w8(0x83);
    if (nbytes >= 0)
    {
        lk_w8(0xC4);
        lk_w8(nbytes);
    }else
    {
        lk_w8(0xEC);
        lk_w8(-nbytes);
    }
}

void lk_slot_move(int opcode, int reg, int offset)
{
    if (offset < 0 || offset > 127) { printf("linker: stack slot offset %d exceeds the imm8 range\n", offset); exit(-1); }
    lk_w8(opcode);
    if (offset == 0)
    {
        lk_w8(0x04 | (reg << 3));
        lk_w8(0x24);
    }else
    {
        lk_w8(0x44 | (reg << 3));
        lk_w8(0x24);
        lk_w8(offset);
    }
}
void lk_load_sp(int reg, int offset)
{
    lk_slot_move(0x8B, reg, offset);
}
void lk_get_sp(int reg, int offset)
{
    lk_slot_move(0x8D, reg, offset);
}

void lk_swap_slots(int a, int b)
{
    lk_w8(0x8B); lk_w8(0x44); lk_w8(0x24); lk_w8(a);
    lk_w8(0x8B); lk_w8(0x54); lk_w8(0x24); lk_w8(b);
    lk_w8(0x89); lk_w8(0x54); lk_w8(0x24); lk_w8(a);
    lk_w8(0x89); lk_w8(0x44); lk_w8(0x24); lk_w8(b);
}

void lk_syscall(int seq, int argc)
{
    int k, offset;
    if (argc > 6)
    {
        offset = (argc - 1) * 4;
        lk_w8(0x8B); lk_w8(0xF4);
        if (offset <= 127) { lk_w8(0x8D); lk_w8(0x7C); lk_w8(0x24); lk_w8(offset); }
        else { lk_w8(0x8D); lk_w8(0xBC); lk_w8(0x24); lk_w4(offset); }
        lk_w8(0x39); lk_w8(0xFE);
        lk_w8(0x73); lk_w8(0x10);
        lk_w8(0x8B); lk_w8(0x06);
        lk_w8(0x8B); lk_w8(0x17);
        lk_w8(0x89); lk_w8(0x16);
        lk_w8(0x89); lk_w8(0x07);
        lk_w8(0x83); lk_w8(0xC6); lk_w8(0x04);
        lk_w8(0x83); lk_w8(0xEF); lk_w8(0x04);
        lk_w8(0xEB); lk_w8(0xEC);
    }else
    {
        k = 0;
        while ( k < argc / 2){lk_swap_slots(k * 4, (argc - 1 - k) * 4);k++;}
    }

    if (argc == 0)
    {
        lk_w8(0x89); lk_w8(0xE2);
        lk_w8(0x89); lk_w8(0xD3);
        lk_w8(0x83); lk_w8(0xE4); lk_w8(0xF0);
        lk_call_iat(seq);
        lk_w8(0x89); lk_w8(0xDC);
    }
    else
    {
        offset = argc * 4;
        lk_w8(0x89); lk_w8(0xE2);
        lk_w8(0x89); lk_w8(0xD3);
        if (offset <= 127) { lk_w8(0x8D); lk_w8(0x42); lk_w8(-offset & 0xFF); }
        else { lk_w8(0x8D); lk_w8(0x82); lk_w4(-offset); }
        lk_w8(0x83); lk_w8(0xE0); lk_w8(0xF0);
        lk_w8(0x31); lk_w8(0xC9);
        lk_w8(0x8B); lk_w8(0x34); lk_w8(0x8A);
        lk_w8(0x89); lk_w8(0x34); lk_w8(0x88);
        lk_w8(0x41);
        lk_w8(0x83); lk_w8(0xF9); lk_w8(argc);
        lk_w8(0x7C); lk_w8(0xF4);
        lk_w8(0x89); lk_w8(0xC4);
        lk_call_iat(seq);
        lk_w8(0x89); lk_w8(0xDC);
    }
}

void lk_startup(int start_func)
{

    lk_and_imm(ESP, -16);
    lk_adj_sp(-8);

    lk_adj_sp(-4);
    lk_push_imm(1);
    lk_call_iat(lk_set_app_type);
    lk_adj_sp(8);

    lk_push_imm(0);
    lk_reg_move(EAX, ESP);
    lk_adj_sp(-16);
    lk_get_sp(ECX, 8);
    lk_get_sp(EDX, 4);
    lk_get_sp(EBX, 0);
    lk_push_reg(EAX);
    lk_push_imm(0);
    lk_push_reg(ECX);
    lk_push_reg(EDX);
    lk_push_reg(EBX);
    lk_call_iat(lk_getmainargs);
    lk_adj_sp(20);
    lk_load_sp(EAX, 0);
    lk_load_sp(EDX, 4);
    lk_adj_sp(16);
    lk_push_reg(EAX);
    lk_push_reg(EDX);
    lk_w8(0xE8); lk_patch(lk_patch_rel, start_func);
    lk_adj_sp(8);
    lk_push_reg(EAX);
    lk_call_iat(EXIT - OPEN);
}

void lk_cmp(int setcc)
{
    lk_w8(0x59);
    lk_w8(0x39); lk_w8(0xC1);
    lk_w8(0x0F); lk_w8(setcc); lk_w8(0xC0);
    lk_w8(0x0F); lk_w8(0xB6); lk_w8(0xC0);
}
void lk_div(int op_rem)
{
    lk_w8(0x59);
    lk_w8(0x91);
    lk_w8(0x99);
    lk_w8(0xF7); lk_w8(0xF9);
    if (op_rem) { lk_w8(0x89); lk_w8(0xD0); }
}

void lk_translate(struct target_mod_t *mod)
{
    int i, opcode, param, total_slots, argc;
    int *code;
    code = mod->code;
    total_slots = mod->code_slots;
    lk_map = malloc(total_slots * sizeof(int));
    if (!lk_map) { printf("linker: out of memory (slot map)\n"); exit(-1); }

    i = 1;
    while ( i < total_slots)
    {
        lk_map[i] = lk_mcode_len;
        opcode = code[i];
        param = (i + 1 < total_slots) ? code[i + 1] : 0;
        switch (opcode)
        {
            case ld_local:
                lk_w8(0x8D); lk_w8(0x85); lk_w4(param * 4); ++i; break;
            case ld_all:
                lk_w8(0xB8); lk_w4(param); ++i; break;
            case ld_addr:
                lk_w8(0xB8); lk_patch(lk_patch_data, param); ++i; break;
            case ld_fn:
                lk_w8(0xB8); lk_patch(lk_patch_code, param); ++i; break;
            case jmp: lk_w8(0xE9); lk_patch(lk_patch_rel, param); ++i; break;
            case jmp_sub: lk_w8(0xE8); lk_patch(lk_patch_rel, param); ++i; break;
            case jmp_acc:
                lk_w8(0x68); lk_patch(lk_patch_code, i + 2);
                lk_w8(0xFF); lk_w8(0xE0);
                ++i; break;
            case jmp_zero: lk_w8(0x85); lk_w8(0xC0); lk_w8(0x0F); lk_w8(0x84);
            lk_patch(lk_patch_rel, param); ++i; break;
            case jmp_nz: lk_w8(0x85); lk_w8(0xC0); lk_w8(0x0F); lk_w8(0x85);
            lk_patch(lk_patch_rel, param); ++i; break;

            case enter_sub:
            lk_w8(0x55); lk_w8(0x89); lk_w8(0xE5);
            lk_w8(0x81); lk_w8(0xEC); lk_w4(param * 4);
            lk_w8(0x83); lk_w8(0xE4); lk_w8(0xF0);
            ++i; break;
            case stack_skip: lk_w8(0x81); lk_w8(0xC4); lk_w4(param * 4); ++i; break;
            case exit_sub: lk_w8(0x89); lk_w8(0xEC); lk_w8(0x5D); lk_w8(0xC3); break;
            case ld_int: case ld32: case ld64: lk_w8(0x8B); lk_w8(0x00); break;
            case ld8:  lk_w8(0x0F); lk_w8(0xB6); lk_w8(0x00); break;
            case ld16: lk_w8(0x0F); lk_w8(0xB7); lk_w8(0x00); break;
            case ld_ch: lk_w8(0x0F); lk_w8(0xBE); lk_w8(0x00); break;
            case st_int: case st32: lk_w8(0x59); lk_w8(0x89); lk_w8(0x01); break;
            case st64:
            lk_w8(0x59); lk_w8(0x89); lk_w8(0x01);
            lk_w8(0x89); lk_w8(0xC2); lk_w8(0xC1); lk_w8(0xFA); lk_w8(0x1F);
            lk_w8(0x89); lk_w8(0x51); lk_w8(0x04); break;
            case st8:  lk_w8(0x59); lk_w8(0x88); lk_w8(0x01); break;
            case st16: lk_w8(0x59); lk_w8(0x66); lk_w8(0x89); lk_w8(0x01); break;
            case st_ch: lk_w8(0x59); lk_w8(0x88); lk_w8(0x01);
            lk_w8(0x0F); lk_w8(0xBE); lk_w8(0xC0); break;
            case op_push: lk_w8(0x50); break;
            case op_bor: lk_w8(0x59); lk_w8(0x09); lk_w8(0xC8); break;
            case op_bxor: lk_w8(0x59); lk_w8(0x31); lk_w8(0xC8); break;
            case op_band: lk_w8(0x59); lk_w8(0x21); lk_w8(0xC8); break;
            case op_eq: lk_cmp(0x94); break;
            case op_ne: lk_cmp(0x95); break;
            case op_lt: lk_cmp(0x9C); break;
            case op_gt: lk_cmp(0x9F); break;
            case op_le: lk_cmp(0x9E); break;
            case op_ge: lk_cmp(0x9D); break;
            case op_shl: lk_w8(0x59); lk_w8(0x91); lk_w8(0xD3); lk_w8(0xE0); break;
            case op_shr: lk_w8(0x59); lk_w8(0x91); lk_w8(0xD3); lk_w8(0xF8); break;
            case op_add: lk_w8(0x59); lk_w8(0x01); lk_w8(0xC8); break;
            case op_sub: lk_w8(0x59); lk_w8(0x29); lk_w8(0xC1); lk_w8(0x89); lk_w8(0xC8); break;
            case op_mul: lk_w8(0x59); lk_w8(0x0F); lk_w8(0xAF); lk_w8(0xC1); break;
            case op_div: lk_div(0); break;
            case op_mod: lk_div(1); break;
            default:
            if (opcode >= OPEN && opcode <= CLRS)
            {

                argc = (param == stack_skip && i + 2 < total_slots) ? code[i + 2] : 0;
                lk_syscall(opcode - OPEN, argc);
                if (opcode == FREE)
                {
                    lk_w8(0x31);
                    lk_w8(0xC0);
                }
            }else
            {
                printf("linker: unknown instruction %d\n", opcode);
                exit(-1);
            }
        }
        ++i;
    }
}

void lk_imp_byte(int b)
{
    lk_import[lk_imp_b] = (uint8_t)b;
    lk_imp_b = lk_imp_b + 1;
}
void lk_imp_word(int v)
{
    lk_imp_byte(v);
    lk_imp_byte(v >> 8);
}
void lk_imp_dword(int v)
{
    lk_imp_byte(v);
    lk_imp_byte(v >> 8);
    lk_imp_byte(v >> 16);
    lk_imp_byte(v >> 24);
}
void lk_build_import()
{
    int i, k, n, total, p, name_len, dll_off, name_area, j,*seq,*name_off;
    char *nm;

    seq = malloc(lk_imp_count * sizeof(int));
    name_off = malloc(lk_imp_count * sizeof(int));
    n = 0; i = 0;
    while ( i < lk_imp_count)
    {
        if(lk_imp_use[i])
        {
            seq[n++] = i;
        }
        ++i;
    }
    lk_imp_func_count = n;
    name_area = 40 + (n + 1) * 8;
    lk_iat_off = 40 + (n + 1) * 4;

    p = name_area; k = 0;
    while ( k < n)
    {
        name_off[k] = p;
        name_len = strlen(lk_imp_name(seq[k])) + 1;
        p = (p + 2 + name_len + 1) & ~1;
        ++k;
    }
    dll_off = p;

    total = dll_off + 11 + 16;
    lk_import = malloc(total);
    memset(lk_import, 0, total);

    lk_imp_b = 0;

    lk_imp_dword(40);
    lk_imp_dword(0);
    lk_imp_dword(0);
    lk_imp_dword(dll_off);
    lk_imp_dword(lk_iat_off);

    k = 0;
    while ( k < 5)
    {
        lk_imp_dword(0);
        ++k;
    }

    k = 0;
    while ( k < n)
    {
        lk_imp_dword(name_off[k]);
        ++k;
    }
    lk_imp_dword(0);

    k = 0;
    while ( k < n)
    {
        lk_imp_dword(name_off[k]);
        ++k;
    }
    lk_imp_dword(0);

    k = 0;
    while ( k < n)
    {
        nm = lk_imp_name(seq[k]);
        name_len = strlen(nm) + 1;
        lk_imp_word(0);
        j = 0;
        while ( j < name_len)
        {
            lk_imp_byte(nm[j]);
            ++j;
        }
        if ((lk_imp_b & 1) != 0)
        lk_imp_byte(0);
        lk_imp_idx[seq[k]] = k;
        ++k;
    }

    nm = "msvcrt.dll";
    j = 0;
    while ( j < 11) { lk_imp_byte(nm[j]); ++j; }
    lk_imp_len = (dll_off + 11 + 3) & ~3;
    free(seq);
    free(name_off);
}

void lk_imp_add_base(int base)
{
    int v, b;
    b = lk_import[lk_imp_b];
    lk_imp_b = lk_imp_b + 1;
    v = b;
    b = lk_import[lk_imp_b];
    lk_imp_b = lk_imp_b + 1;
    v = v | (b << 8);
    b = lk_import[lk_imp_b];
    lk_imp_b = lk_imp_b + 1;
    v = v | (b << 16);
    b = lk_import[lk_imp_b];
    lk_imp_b = lk_imp_b + 1;
    v = v | (b << 24);
    v = v + base;
    lk_imp_b = lk_imp_b - 4;
    lk_imp_dword(v);
}
void lk_imp_jmp_dword()
{
    lk_imp_b = lk_imp_b + 4;
}
void lk_imp_reloc(int base)
{
    int k, n;
    n = lk_imp_func_count;
    lk_imp_b = 0;
    lk_imp_add_base(base);
    lk_imp_jmp_dword();
    lk_imp_jmp_dword();
    lk_imp_add_base(base);
    lk_imp_add_base(base);
    k = 0; while ( k < 5) { lk_imp_jmp_dword(); ++k; }
    k = 0; while ( k < n) { lk_imp_add_base(base); ++k; }
    lk_imp_jmp_dword();
    k = 0; while ( k < n) { lk_imp_add_base(base); ++k; }
    lk_imp_jmp_dword();
}

void lk_reloc_sort()
{
    int i, j, key;
    i = 1;
    while (i < lk_reloc_count)
    {
        key = lk_reloc[i];
        j = i - 1;
        while (j >= 0 && lk_reloc[j] > key)
        {
            lk_reloc[j + 1] = lk_reloc[j];
            --j;
        }
        lk_reloc[j + 1] = key; ++i;
    }
}

void lk_reloc_byte(int b)
{
    lk_reloc_buf[lk_reloc_b] = (uint8_t)b;
    lk_reloc_b = lk_reloc_b + 1;
}
void lk_reloc_word(int v)
{
    lk_reloc_byte(v);
    lk_reloc_byte(v >> 8);
}
void lk_reloc_dword(int v)
{
    lk_reloc_byte(v);
    lk_reloc_byte(v >> 8);
    lk_reloc_byte(v >> 16);
    lk_reloc_byte(v >> 24);
}

uint8_t *lk_build_reloc(int *out_len)
{
    int p, q, page, cnt, block_len, total_len;
    lk_reloc_sort();

    total_len = 0; p = 0;
    while (p < lk_reloc_count)
    {
        page = lk_reloc[p] & ~0xFFF;
        cnt = 0;
        while (p < lk_reloc_count && (lk_reloc[p] & ~0xFFF) == page)
        {
            ++p;
            ++cnt;
        }
        block_len = 8 + cnt * 2;

        if (cnt & 1)
        block_len = block_len + 2;

        total_len = total_len + block_len;
    }
    lk_reloc_buf = malloc(total_len + 16);

    lk_reloc_b = 0; p = 0;
    while (p < lk_reloc_count)
    {
        page = lk_reloc[p] & ~0xFFF;
        cnt = 0; q = p;
        while (q < lk_reloc_count && (lk_reloc[q] & ~0xFFF) == page)
        {
            ++q;
            ++cnt;
        }

        block_len = 8 + cnt * 2;

        if (cnt & 1)
        block_len = block_len + 2;

        lk_reloc_dword(page);
        lk_reloc_dword(block_len);

        while (p < q)
        {
            lk_reloc_word(0x3000 | (lk_reloc[p] & 0xFFF));
            ++p;
        }

        if (cnt & 1)
        lk_reloc_word(0);
    }
    *out_len = lk_reloc_b;
    return lk_reloc_buf;
}

char *default_out_name(char *suffix)
{
    char *nm, *dot, *slash;
    nm = malloc(strlen(g_src_name) + strlen(suffix) + 1);
    strcpy(nm, g_src_name);
    slash = strrchr(nm, '\\');

    if (!slash)
        slash = strrchr(nm, '/');

    dot = strrchr(nm, '.');

    if (dot && (!slash || dot > slash))
        *dot = 0;

    strcat(nm, suffix);

    return nm;
}
void lk_write_section(struct FILE *f, uint8_t *data, int len, int raw_len)
{
    uint8_t *zero;
    zero = malloc(512);
    if (!zero) { printf("linker: out of memory (alignment padding)\n"); exit(-1); }
    memset(zero, 0, 512);
    if (fwrite(data, 1, len, f) != len) { printf("linker: failed to write the output file (disk full?)\n"); exit(-1); }

    if (raw_len > len && fwrite(zero, 1, raw_len - len, f) != raw_len - len)
    { printf("linker: failed to write the output file (disk full?)\n"); exit(-1); }

    free(zero);
}

int lk_gen_pe(struct target_mod_t *mod, char *out_name_arg)
{
    int entry_addr, main_slot, data_len, reloc_len,text_rva, text_file, text_raw, data_rva, data_file, data_raw,imp_rva, imp_file, imp_raw, reloc_rva,
            reloc_file, reloc_raw, image_size;
    uint32_t base_addr, val;
    uint8_t *pe_hdr, *reloc_tab;
    struct lk_patch_item_t *item, *tmp_item;
    char *out_name;
    struct FILE *f;
    uint8_t *dos_hdr,*dos_stub;
    dos_hdr = malloc(64);
    if (!dos_hdr) { printf("linker: out of memory (DOS header)\n"); exit(-1); }
    memset(dos_hdr, 0, 64);
    dos_hdr[0] = 0x4D;   dos_hdr[1] = 0x5A;   dos_hdr[2] = 0x90;   dos_hdr[3] = 0x00;   dos_hdr[4] = 0x03;   dos_hdr[5] = 0x00;   dos_hdr[6] = 0x00;   dos_hdr[7] = 0x00;
    dos_hdr[8] = 0x04;   dos_hdr[9] = 0x00;   dos_hdr[10] = 0x00;  dos_hdr[11] = 0x00;  dos_hdr[12] = 0xFF;  dos_hdr[13] = 0xFF;  dos_hdr[14] = 0x00;  dos_hdr[15] = 0x00;
    dos_hdr[16] = 0xB8;  dos_hdr[17] = 0x00;  dos_hdr[18] = 0x00;  dos_hdr[19] = 0x00;  dos_hdr[20] = 0x00;  dos_hdr[21] = 0x00;  dos_hdr[22] = 0x00;  dos_hdr[23] = 0x00;
    dos_hdr[24] = 0x40;  dos_hdr[25] = 0x00;  dos_hdr[26] = 0x00;  dos_hdr[27] = 0x00;
    /* DOS header reserved area: this linker's own signature */
    dos_hdr[28] = 0x5A;  dos_hdr[29] = 0x61;  dos_hdr[30] = 0x6F;  dos_hdr[31] = 0x28;
    dos_hdr[32] = 0x43;  dos_hdr[33] = 0x29;  dos_hdr[34] = 0x32;  dos_hdr[35] = 0x30;
    dos_hdr[36] = 0x32;  dos_hdr[37] = 0x36;  dos_hdr[38] = 0x00;  dos_hdr[39] = 0x00;
    dos_hdr[40] = 0x00;  dos_hdr[41] = 0x00;  dos_hdr[42] = 0x00;  dos_hdr[43] = 0x00;
    dos_hdr[44] = 0x00;  dos_hdr[45] = 0x00;  dos_hdr[46] = 0x00;  dos_hdr[47] = 0x00;
    dos_hdr[48] = 0x00;  dos_hdr[49] = 0x00;  dos_hdr[50] = 0x00;  dos_hdr[51] = 0x00;
    dos_hdr[52] = 0x00;  dos_hdr[53] = 0x00;  dos_hdr[54] = 0x00;  dos_hdr[55] = 0x00;
    dos_hdr[56] = 0x00;  dos_hdr[57] = 0x00;  dos_hdr[58] = 0x00;  dos_hdr[59] = 0x00;
    dos_hdr[60] = 0x80;  dos_hdr[61] = 0x00;  dos_hdr[62] = 0x00;  dos_hdr[63] = 0x00;
    dos_stub = malloc(64);
    if (!dos_stub) { printf("linker: out of memory (DOS stub)\n"); exit(-1); }
    memset(dos_stub, 0, 64);
    dos_stub[0] = 0x0e;   dos_stub[1] = 0x1f;   dos_stub[2] = 0xba;   dos_stub[3] = 0x0e;   dos_stub[4] = 0x00;   dos_stub[5] = 0xb4;   dos_stub[6] = 0x09;   dos_stub[7] = 0xcd;
    dos_stub[8] = 0x21;   dos_stub[9] = 0xb8;   dos_stub[10] = 0x01;  dos_stub[11] = 0x4c;  dos_stub[12] = 0xcd;  dos_stub[13] = 0x21;  dos_stub[14] = 0x54;  dos_stub[15] = 0x68;
    dos_stub[16] = 0x69;  dos_stub[17] = 0x73;  dos_stub[18] = 0x20;  dos_stub[19] = 0x70;  dos_stub[20] = 0x72;  dos_stub[21] = 0x6f;  dos_stub[22] = 0x67;  dos_stub[23] = 0x72;
    dos_stub[24] = 0x61;  dos_stub[25] = 0x6d;  dos_stub[26] = 0x20;  dos_stub[27] = 0x63;  dos_stub[28] = 0x61;  dos_stub[29] = 0x6e;  dos_stub[30] = 0x6e;  dos_stub[31] = 0x6f;
    dos_stub[32] = 0x74;  dos_stub[33] = 0x20;  dos_stub[34] = 0x62;  dos_stub[35] = 0x65;  dos_stub[36] = 0x20;  dos_stub[37] = 0x72;  dos_stub[38] = 0x75;  dos_stub[39] = 0x6e;
    dos_stub[40] = 0x20;  dos_stub[41] = 0x69;  dos_stub[42] = 0x6e;  dos_stub[43] = 0x20;  dos_stub[44] = 0x44;  dos_stub[45] = 0x4f;  dos_stub[46] = 0x53;  dos_stub[47] = 0x20;
    dos_stub[48] = 0x6d;  dos_stub[49] = 0x6f;  dos_stub[50] = 0x64;  dos_stub[51] = 0x65;  dos_stub[52] = 0x2e;  dos_stub[53] = 0x0d;  dos_stub[54] = 0x0d;  dos_stub[55] = 0x0a;
    dos_stub[56] = 0x24;  dos_stub[57] = 0x00;  dos_stub[58] = 0x00;  dos_stub[59] = 0x00;  dos_stub[60] = 0x00;  dos_stub[61] = 0x00;  dos_stub[62] = 0x00;  dos_stub[63] = 0x00;

    main_slot = mod->entry_slot;

    lk_mcode_cap = src_buf_size * 2;lk_mcode = malloc(lk_mcode_cap);lk_mcode_len = 0;
    if (!lk_mcode) { printf("linker: out of memory (machine code buffer)\n"); exit(-1); }
    lk_patch_list = 0;lk_reloc_count = 0;lk_reloc_cap = 0;lk_reloc = 0;
    memset(lk_imp_use, 0, lk_imp_count * sizeof(int));
    lk_startup(main_slot); lk_translate(mod);

    lk_build_import();

    base_addr = 0x00400000;
    data_len = mod->data_len;
    if (data_len == 0) data_len = 4;
    text_rva = 0x1000; text_file = 0x400; text_raw = align_pos(lk_mcode_len, 0x200);
    data_rva = align_pos(text_rva + lk_mcode_len, 0x1000);
    data_file = text_file + text_raw; data_raw = align_pos(data_len, 0x200);
    imp_rva = align_pos(data_rva + data_len, 0x1000);
    imp_file = data_file + data_raw; imp_raw = align_pos(lk_imp_len, 0x200);
    lk_imp_reloc(imp_rva);

    item = lk_patch_list;
    while ( item)
    {
        if (item->type == lk_patch_rel)
        val = (uint32_t)(lk_map[item->target] - (item->pos + 4));

        else if (item->type == lk_patch_data)
        {
            val = base_addr + data_rva + item->target;
            lk_reloc_rec(text_rva + item->pos);
        }else if (item->type == lk_patch_code)
        {
            val = base_addr + text_rva + lk_map[item->target];
            lk_reloc_rec(text_rva + item->pos);
        }else
        {
            val = base_addr + imp_rva + lk_iat_off + lk_imp_idx[item->target] * 4;
            lk_reloc_rec(text_rva + item->pos);
        }
        lk_w32(lk_mcode, item->pos, val); tmp_item = item; item = item->next; free(tmp_item);
    }
    lk_patch_list = ((void *)0);

    reloc_tab = lk_build_reloc(&reloc_len);

    reloc_rva = align_pos(imp_rva + lk_imp_len, 0x1000);
    reloc_file = imp_file + imp_raw;
    reloc_raw = align_pos(reloc_len, 0x200);
    image_size = align_pos(reloc_rva + reloc_len, 0x1000);

    pe_hdr = malloc(0x400);
    if (!pe_hdr) { printf("linker: out of memory (PE header)\n"); exit(-1); }
    memset(pe_hdr, 0, 0x400);
    memcpy(pe_hdr, dos_hdr, 64);
    memcpy(pe_hdr + 0x40, dos_stub, 64);
    pe_hdr[0x80] = 'P'; pe_hdr[0x81] = 'E';
    lk_w16(pe_hdr, 0x84, 0x014C);
    lk_w16(pe_hdr, 0x86, 4);
    lk_w16(pe_hdr, 0x94, 224);
    lk_w16(pe_hdr, 0x96, 0x0102);
    lk_w16(pe_hdr, 0x98, 0x10B);
    pe_hdr[0x9A] = 1;
    lk_w32(pe_hdr, 0x9C, text_raw);
    lk_w32(pe_hdr, 0xA0, data_raw + imp_raw + reloc_raw);
    lk_w32(pe_hdr, 0xA8, text_rva);
    lk_w32(pe_hdr, 0xAC, text_rva);
    lk_w32(pe_hdr, 0xB0, data_rva);
    lk_w32(pe_hdr, 0xB4, base_addr);
    lk_w32(pe_hdr, 0xB8, 0x1000);
    lk_w32(pe_hdr, 0xBC, 0x200);
    lk_w16(pe_hdr, 0xC0, 4);
    lk_w16(pe_hdr, 0xC8, 4);
    lk_w32(pe_hdr, 0xD0, image_size);
    lk_w32(pe_hdr, 0xD4, 0x400);
    lk_w16(pe_hdr, 0xDC, 3);
    lk_w16(pe_hdr, 0xDE, 0x0040);
    lk_w32(pe_hdr, 0xE0, 0x100000);
    lk_w32(pe_hdr, 0xE4, 0x1000);
    lk_w32(pe_hdr, 0xE8, 0x100000);
    lk_w32(pe_hdr, 0xEC, 0x1000);
    lk_w32(pe_hdr, 0xF4, 16);
    lk_w32(pe_hdr, 0x100, imp_rva);
    lk_w32(pe_hdr, 0x104, 40);
    lk_w32(pe_hdr, 0x120, reloc_rva);
    lk_w32(pe_hdr, 0x124, reloc_len);
    lk_w32(pe_hdr, 0x158, imp_rva + lk_iat_off);
    lk_w32(pe_hdr, 0x15C, (lk_imp_func_count + 1) * 4);

    memcpy(pe_hdr + 0x178, ".text", 5);
    lk_w32(pe_hdr, 0x180, lk_mcode_len); lk_w32(pe_hdr, 0x184, text_rva);
    lk_w32(pe_hdr, 0x188, text_raw);   lk_w32(pe_hdr, 0x18C, text_file);
    lk_w32(pe_hdr, 0x19C, 0x60000020);
    memcpy(pe_hdr + 0x1A0, ".data", 5);
    lk_w32(pe_hdr, 0x1A8, data_len);     lk_w32(pe_hdr, 0x1AC, data_rva);
    lk_w32(pe_hdr, 0x1B0, data_raw);   lk_w32(pe_hdr, 0x1B4, data_file);
    lk_w32(pe_hdr, 0x1C4, 0xC0000040);
    memcpy(pe_hdr + 0x1C8, ".idata", 6);
    lk_w32(pe_hdr, 0x1D0, lk_imp_len); lk_w32(pe_hdr, 0x1D4, imp_rva);
    lk_w32(pe_hdr, 0x1D8, imp_raw);     lk_w32(pe_hdr, 0x1DC, imp_file);
    lk_w32(pe_hdr, 0x1EC, 0xC0000040);
    memcpy(pe_hdr + 0x1F0, ".reloc", 6);
    lk_w32(pe_hdr, 0x1F8, reloc_len);   lk_w32(pe_hdr, 0x1FC, reloc_rva);
    lk_w32(pe_hdr, 0x200, reloc_raw); lk_w32(pe_hdr, 0x204, reloc_file);
    lk_w32(pe_hdr, 0x214, 0x42000040);

    out_name = out_name_arg ? out_name_arg : default_out_name(".exe");
    f = fopen(out_name, "wb");
    if (!f)
    {
    printf("linker: cannot create the output file %s\n", out_name);
    free(dos_hdr); free(dos_stub); free(pe_hdr);
    free(lk_mcode); free(lk_import); free(reloc_tab);
    free(lk_reloc); free(lk_map);
    free(lk_imp_use); free(lk_imp_idx); free(lk_sys_name);
    if (!out_name_arg) free(out_name);
    return -1;
    }
    if (fwrite(pe_hdr, 1, 0x400, f) != 0x400) { printf("linker: failed to write the PE header (disk full?)\n"); exit(-1); }
    lk_write_section(f, lk_mcode, lk_mcode_len, text_raw);
    lk_write_section(f, (uint8_t *)mod->data, data_len, data_raw);
    lk_write_section(f, lk_import, lk_imp_len, imp_raw);
    lk_write_section(f, reloc_tab, reloc_len, reloc_raw);
    if (fclose(f)) { printf("linker: warning: failed to close the output file %s\n", out_name); }
    free(dos_hdr); free(dos_stub); free(pe_hdr);
    free(lk_mcode); free(lk_import); free(reloc_tab);
    free(lk_reloc); free(lk_map);
    free(lk_imp_use); free(lk_imp_idx); free(lk_sys_name);
    if (!out_name_arg) free(out_name);

    return 0;
}
void init_lk_sys_names()
{
    lk_imp_use = malloc(lk_imp_count * sizeof(int));
    memset(lk_imp_use, 0, lk_imp_count * sizeof(int));
    lk_imp_idx = malloc(lk_imp_count * sizeof(int));
    memset(lk_imp_idx, 0, lk_imp_count * sizeof(int));
    lk_sys_name = malloc(lk_sys_count * sizeof(char *));

    lk_sys_name[0]  = "_open";  lk_sys_name[1]  = "_read";  lk_sys_name[2]  = "_creat"; lk_sys_name[3]  = "_write";
    lk_sys_name[4]  = "_lseek"; lk_sys_name[5]  = "_close"; lk_sys_name[6]  = "fopen";  lk_sys_name[7]  = "fwrite";
    lk_sys_name[8]  = "fread";  lk_sys_name[9]  = "fclose"; lk_sys_name[10] = "strlen"; lk_sys_name[11] = "printf";
    lk_sys_name[12] = "malloc"; lk_sys_name[13] = "memset"; lk_sys_name[14] = "memcmp"; lk_sys_name[15] = "realloc";
    lk_sys_name[16] = "free";   lk_sys_name[17] = "memcpy"; lk_sys_name[18] = "strcpy"; lk_sys_name[19] = "strncpy";
    lk_sys_name[20] = "strcmp"; lk_sys_name[21] = "strncmp";lk_sys_name[22] = "strcat"; lk_sys_name[23] = "strrchr";
    lk_sys_name[24] = "strchr"; lk_sys_name[25] = "_strdup";lk_sys_name[26] = "exit"; lk_sys_name[27] = "_getch"; lk_sys_name[28] = "_kbhit"; lk_sys_name[29] = "system";
}

int IR_SLOT_W(int op)
{
    if (op <= stack_skip || op == ld_addr || op == ld_fn || op == jmp_acc) return 2;
    return 1;
}

void ir_normalize()
{
    int i, total_slots, op, arg, k;
    total_slots = ((int)g_code - (int)g_code_base) / sizeof(int) + 1;
    i = 1;
    while (i < total_slots)
    {
        op = g_code_base[i];
        if (op == jmp || op == jmp_sub || op == jmp_zero || op == jmp_nz || op == ld_fn)
        {
            arg = g_code_base[i + 1];
            g_code_base[i + 1] = (arg - (int)g_code_base) / sizeof(int);
            i = i + 2;
        }
        else { i = i + IR_SLOT_W(op); }
    }
    k = 0;
    while (k < g_addr_slot_count)
    {
        i = g_addr_slot[k];
        g_code_base[i - 1] = ld_addr;
        g_code_base[i] = g_code_base[i] - (int)g_data_base;
        ++k;
    }
}

void ir_localize(struct target_mod_t *mod)
{
    int i, op;
    i = 1;
    while (i < mod->code_slots)
    {
        op = mod->code[i];
        if (op == jmp || op == jmp_sub || op == jmp_zero || op == jmp_nz || op == ld_fn)
        {
        mod->code[i + 1] = (int)(mod->code + mod->code[i + 1]);
        i = i + 2;
        }
        else if (op == ld_addr)
        {
            mod->code[i] = ld_all;
            mod->code[i + 1] = (int)mod->data + mod->code[i + 1];
            i = i + 2;
        }
        else { i = i + IR_SLOT_W(op); }
    }
}

void ir_optimize()
{
    int i, wr, total_slots, op, arith, lval, rval, res, foldable, k, data_len, *barrier, *map;
    total_slots = ((int)g_code - (int)g_code_base) / sizeof(int) + 1;
    data_len = (int)g_data - (int)g_data_base;
    barrier = malloc((total_slots + 1) * sizeof(int));
    map = malloc((total_slots + 1) * sizeof(int));
    if (!barrier || !map) { printf("ir optimizer: out of memory\n"); exit(-1); }
    memset(barrier, 0, (total_slots + 1) * sizeof(int));
    i = 1;
    while (i < total_slots)
    {
        op = g_code_base[i];
        if (op == jmp || op == jmp_sub || op == jmp_zero || op == jmp_nz || op == ld_fn)
        {
            barrier[g_code_base[i + 1]] = 1;
            i = i + 2;
        }
        else { i = i + IR_SLOT_W(op); }
    }
    wr = 1; i = 1;
    while (i < total_slots)
    {
        map[i] = wr;
        foldable = 0;
        if (i + 5 < total_slots && (g_code_base[i] == ld_all || g_code_base[i] == ld_addr) && g_code_base[i + 2] == op_push && g_code_base[i + 3] == ld_all)
        {
            arith = g_code_base[i + 5];
            if (g_code_base[i] == ld_addr)
            {
                if ((arith == op_add || arith == op_sub) && !barrier[i + 1] && !barrier[i + 2] && !barrier[i + 3] && !barrier[i + 4] && !barrier[i + 5])
                {
                    if (arith == op_add) res = g_code_base[i + 1] + g_code_base[i + 4];
                    else res = g_code_base[i + 1] - g_code_base[i + 4];
                    if (res >= 0 && res < data_len) foldable = 1;
                }
            }
            else if (arith == op_add || arith == op_sub || arith == op_mul || arith == op_band || arith == op_bor || arith == op_bxor ||
                       arith == op_eq || arith == op_ne || arith == op_lt || arith == op_gt || arith == op_le || arith == op_ge)
            {
                if (!barrier[i + 1] && !barrier[i + 2] && !barrier[i + 3] && !barrier[i + 4] && !barrier[i + 5]) foldable = 1;
            }
        }
        else if (i + 5 < total_slots && g_code_base[i] == ld_all && g_code_base[i + 2] == op_push && g_code_base[i + 3] == ld_addr && g_code_base[i + 5] == op_add)
        {
            if (!barrier[i + 1] && !barrier[i + 2] && !barrier[i + 3] && !barrier[i + 4] && !barrier[i + 5])
            {
                arith = op_add;
                res = g_code_base[i + 1] + g_code_base[i + 4];
                if (res >= 0 && res < data_len) foldable = 2;
            }
        }
        if (foldable)
        {
            lval = g_code_base[i + 1];
            rval = g_code_base[i + 4];
            res = 0;
            switch (arith)
            {
                case op_add: res = lval + rval; break;
                case op_sub: res = lval - rval; break;
                case op_mul: res = lval * rval; break;
                case op_band: res = lval & rval; break;
                case op_bor: res = lval | rval; break;
                case op_bxor: res = lval ^ rval; break;
                case op_eq: res = lval == rval; break;
                case op_ne: res = lval != rval; break;
                case op_lt: res = lval < rval; break;
                case op_gt: res = lval > rval; break;
                case op_le: res = lval <= rval; break;
                case op_ge: res = lval >= rval; break;
            }
            if (foldable == 2) g_code_base[wr] = ld_addr;
            else g_code_base[wr] = g_code_base[i];
            g_code_base[wr + 1] = res;
            k = i + 1;
            while (k <= i + 5) { map[k] = wr; ++k; }
            wr = wr + 2;
            i = i + 6;
        }
        else
        {
            op = g_code_base[i];
            g_code_base[wr] = op;
            if (IR_SLOT_W(op) == 2)
            {
                map[i + 1] = wr + 1;
                g_code_base[wr + 1] = g_code_base[i + 1];
                wr = wr + 2;
                i = i + 2;
            }else
            {
                wr = wr + 1;
                i = i + 1;
            }
        }
    }
    map[total_slots] = wr;
    i = 1;
    while (i < wr)
    {
        op = g_code_base[i];
        if (op == jmp || op == jmp_sub || op == jmp_zero || op == jmp_nz || op == ld_fn)
        {
            g_code_base[i + 1] = map[g_code_base[i + 1]];
            i = i + 2;
        }
        else { i = i + IR_SLOT_W(op); }
    }
    g_entry_slot = map[g_entry_slot];
    g_code = g_code_base + (wr - 1);
    free(barrier);
    free(map);
}

void ir_write_int(struct FILE *f, int v, char *buf)
{
    buf[0] = v; buf[1] = v >> 8; buf[2] = v >> 16; buf[3] = v >> 24;
    if (fwrite(buf, 1, 4, f) != 4) { printf("failed to write the IR file (disk full?)\n"); exit(-1); }
}
int ir_read_int(struct FILE *f, char *buf)
{
    int v;
    if (fread(buf, 1, 4, f) != 4) { printf("truncated IR file\n"); exit(-1); }
    v = (buf[0] & 255) | ((buf[1] & 255) << 8) | ((buf[2] & 255) << 16) | ((buf[3] & 255) << 24);
    return v;
}
void save_ir(char *nm)
{
    struct FILE *f;
    int data_len, code_slots, k;
    char *buf;
    data_len = (int)g_data - (int)g_data_base;
    code_slots = ((int)g_code - (int)g_code_base) / sizeof(int) + 1;
    f = fopen(nm, "wb");
    if (!f) { printf("cannot create the IR file %s\n", nm); exit(-1); }
    buf = malloc(4);
    if (fwrite("ZAOI", 1, 4, f) != 4) { printf("failed to write the IR header (disk full?)\n"); exit(-1); }
    ir_write_int(f, 1, buf);
    ir_write_int(f, g_entry_slot, buf);
    ir_write_int(f, data_len, buf);
    ir_write_int(f, code_slots, buf);
    if (fwrite(g_data_base, 1, data_len, f) != data_len) { printf("failed to write the IR data section (disk full?)\n"); exit(-1); }
    k = 0;
    while (k < code_slots) { ir_write_int(f, g_code_base[k], buf); ++k; }
    free(buf);
    if (fclose(f)) { printf("warning: failed to close the IR file %s\n", nm); }
}

struct target_mod_t *load_module(char *nm)
{
    struct FILE *f;
    struct target_mod_t *mod;
    int magic, version, k;
    char *buf;
    f = fopen(nm, "rb");
    if (!f) { printf("cannot open the IR file %s\n", nm); exit(-1); }
    buf = malloc(4);
    magic = ir_read_int(f, buf);
    if (magic != ('Z' | ('A' << 8) | ('O' << 16) | ('I' << 24)))
    { printf("invalid IR file %s\n", nm); exit(-1); }
    version = ir_read_int(f, buf);
    if (version != 1) { printf("unsupported IR version %d\n", version); exit(-1); }
    mod = malloc(sizeof(struct target_mod_t));

    mod->entry_slot = ir_read_int(f, buf);
    mod->data_len = ir_read_int(f, buf);
    mod->code_slots = ir_read_int(f, buf);
    if (mod->data_len < 0 || mod->data_len > 2147483646 || mod->code_slots < 1 || mod->code_slots > 2147483647 / sizeof(int))
    { printf("invalid IR file header %s\n", nm); exit(-1); }

    mod->data = malloc(mod->data_len + 1);
    mod->code = malloc(mod->code_slots * sizeof(int));
    if (!mod->data || !mod->code) { printf("ir: out of memory %s\n", nm); exit(-1); }

    if (fread(mod->data, 1, mod->data_len, f) != mod->data_len)
    { printf("truncated IR file (data section) %s\n", nm); exit(-1); }
    k = 0;
    while (k < mod->code_slots) { mod->code[k] = ir_read_int(f, buf); ++k; }
    free(buf);
    fclose(f);
    if (mod->code[0] != 0) { printf("ir: slot 0 must be 0\n"); exit(-1); }
    return mod;
}
void load_ir(char *nm)
{
    struct target_mod_t *mod;
    mod = load_module(nm);
    if (mod->data_len >= src_buf_size || mod->code_slots >= src_buf_size / 4)
    { printf("IR file too large %s (data len=%d code slots=%d)\n", nm, mod->data_len, mod->code_slots); exit(-1); }
    memcpy(g_data_base, mod->data, mod->data_len);
    memcpy(g_code_base, mod->code, mod->code_slots * sizeof(int));
    g_entry_slot = mod->entry_slot;
    g_data = (char *)((int)g_data_base + mod->data_len);
    g_code = g_code_base + (mod->code_slots - 1);
    free(mod->code);
    free(mod->data);
    free(mod);
}

int emit_slot()
{
    return ((int)g_code - (int)g_code_base) / sizeof(int);
}
void emit(int op)
{
    if (g_code > g_code_base + src_buf_size / 4 - 1024) { printf("ir: code section buffer overflow\n"); exit(-1); }
    *++g_code = op;
}
void emit_arg(int op, int arg)
{
    emit(op);
    *++g_code = arg;
}
int emit_data(char *byte, int len)
{
    int offset, k;
    if ((int)g_data + len + sizeof(int) > (int)g_data_base + src_buf_size) { printf("ir: data section buffer overflow\n"); exit(-1); }
    offset = (int)g_data - (int)g_data_base;
    k = 0;
    while (k < len) { *g_data++ = byte[k]; ++k; }
    g_data = (char *)(((int)g_data + sizeof(int) - 1) & -sizeof(int));
    return offset;
}
void backfill_slot(int sl, int val)
{
    if (sl < 0 || sl > emit_slot()) { printf("backfill slot: slot index out of range %d\n", sl); exit(-1); }
    g_code_base[sl] = val;
}

void verify_ir(struct target_mod_t *mod)
{
    int i, op, arg, total_slots, got_argc, *bound;
    total_slots = mod->code_slots;
    if (mod->code[0] != 0)
    { printf("ir: slot 0 must be 0\n"); exit(-1); }
    if (mod->entry_slot < 1 || mod->entry_slot >= total_slots)
    { printf("ir: entry slot out of range %d\n", mod->entry_slot); exit(-1); }
    bound = malloc(total_slots * sizeof(int));if (!bound) { printf("ir: out of memory (instruction boundary table)\n"); exit(-1); }
    memset(bound, 0, total_slots * sizeof(int));
    i = 1;
    while (i < total_slots)
    {
            op = mod->code[i];
    if (op < ld_local || op > jmp_acc)
    { printf("ir: slot %d has unknown opcode %d\n", i, op); exit(-1); }
    bound[i] = 1;
    if (op == jmp || op == jmp_sub || op == jmp_zero || op == jmp_nz || op == ld_fn)
    {
        if (i + 1 >= total_slots) { printf("ir: slot %d jump is missing an operand\n", i); exit(-1); }
        arg = mod->code[i + 1];
        if (arg < 1 || arg >= total_slots) { printf("ir: slot %d jump target out of range %d\n", i, arg); exit(-1); }
        if (op == jmp_sub && i + 2 >= total_slots) { printf("ir: slot %d call is missing a return slot\n", i); exit(-1); }
        i = i + 2;
    }
    else if (op == ld_addr)
    {
        if (i + 1 >= total_slots) { printf("ir: slot %d load-address is missing an operand\n", i); exit(-1); }
        arg = mod->code[i + 1];
        if (arg < 0 || arg >= mod->data_len) { printf("ir: slot %d data offset out of range %d\n", i, arg); exit(-1); }
        i = i + 2;
    }
    else if (op == jmp_acc)
    {
        if (i + 1 >= total_slots) { printf("ir: slot %d jump-accumulator is missing an operand\n", i); exit(-1); }
        arg = mod->code[i + 1];
        if (arg < 0 || arg > 255) { printf("ir: slot %d jump-accumulator argument count %d is illegal\n", i, arg); exit(-1); }
        if (arg > 0 && (i + 3 >= total_slots || mod->code[i + 2] != stack_skip || mod->code[i + 3] != arg))
        { printf("ir: slot %d must be followed by a stack skip matching its argument count\n", i); exit(-1); }
        i = i + 2;
    }
    else if (op >= OPEN && op <= CLRS)
    {
        got_argc = g_sys_argc[op];
        if (!(got_argc == 0 && (i + 1 >= total_slots || mod->code[i + 1] != stack_skip)))
        {
        if (i + 2 >= total_slots || mod->code[i + 1] != stack_skip)
        { printf("ir: slot %d system call must be followed by a stack skip\n", i); exit(-1); }
        arg = mod->code[i + 2];
        if ((got_argc >= 0 && arg != got_argc) || (got_argc < 0 && arg < 1))
        { printf("ir: slot %d system call with illegal argument count %d\n", i, arg); exit(-1); }
        }
        i = i + 1;
    }
    else if (IR_SLOT_W(op) == 2)
    {
        if (i + 1 >= total_slots) { printf("ir: slot %d is missing an operand\n", i); exit(-1); }
        i = i + 2;
    }
    else { i = i + 1; }
    }
    if (!bound[mod->entry_slot])
    { printf("ir: entry slot %d is not on an instruction boundary\n", mod->entry_slot); exit(-1); }
    i = 1;
    while (i < total_slots)
    {
            op = mod->code[i];
    if (op == jmp || op == jmp_sub || op == jmp_zero || op == jmp_nz || op == ld_fn)
    {
        if (!bound[mod->code[i + 1]])
        { printf("ir: slot %d jump target %d is not on an instruction boundary\n", i, mod->code[i + 1]); exit(-1); }
        i = i + 2;
    }
    else { i = i + IR_SLOT_W(op); }
    }
free(bound);
}

void print_ir(struct target_mod_t *mod)
{
    int i, op;
    i = 1;
    while (i < mod->code_slots)
    {
        op = mod->code[i];
        printf("%d: %s", i, g_opname[op]);
        if (IR_SLOT_W(op) == 2) { printf(" %d\n", mod->code[i + 1]); i = i + 2; }
        else { printf("\n"); i = i + 1; }
    }
}

struct target_mod_t *gen_module()
{
    struct target_mod_t *mod;
    mod = malloc(sizeof(struct target_mod_t));
    mod->code = g_code_base;
    mod->code_slots = ((int)g_code - (int)g_code_base) / sizeof(int) + 1;
    mod->data = g_data_base;
    mod->data_len = (int)g_data - (int)g_data_base;
    mod->entry_slot = g_entry_slot;
    return mod;
}

int run_vm_backend(struct target_mod_t *mod, char *out_name, int arg_count, char **argv)
{
    struct target_mod_t *local_mod;
    local_mod = malloc(sizeof(struct target_mod_t));
    local_mod->code = malloc(mod->code_slots * sizeof(int));
    memcpy(local_mod->code, mod->code, mod->code_slots * sizeof(int));
    local_mod->code_slots = mod->code_slots;

    local_mod->data = malloc(mod->data_len + 1);
    memcpy(local_mod->data, mod->data, mod->data_len);
    local_mod->data[mod->data_len] = 0;
    local_mod->data_len = mod->data_len;
    local_mod->entry_slot = mod->entry_slot;
    ir_localize(local_mod);
    g_next_ins = local_mod->code + local_mod->entry_slot;
    g_stack_top = (int *)((int)g_stack_top + src_buf_size);
    *--g_stack_top = EXIT;
    *--g_stack_top = op_push;
    g_stack_top_bak = g_stack_top;
    *--g_stack_top = arg_count;
    *--g_stack_top = (int)argv;
    *--g_stack_top = (int)g_stack_top_bak;
    return run();
}

int run_pe_backend(struct target_mod_t *mod, char *out_name, int arg_count, char **argv)
{
    init_lk_sys_names();
    return lk_gen_pe(mod, out_name);
}

void cw_str(struct FILE *f, char *s)
{
    int len;
    len = strlen(s);
    if (fwrite(s, 1, len, f) != len) { printf("c backend: failed to write the output file (disk full?)\n"); exit(-1); }
}

void cw_int(struct FILE *f, int v)
{
    int bit;
    bit = v % 10;
    if (bit < 0) bit = -bit;
    if (v < 0)
    {
        cw_str(f, "-");
        if (v <= -10) cw_int(f, -(v / 10));
    }
    else if (v >= 10) cw_int(f, v / 10);
    cw_num_buf[0] = '0' + bit;
    cw_num_buf[1] = 0;
    fwrite(cw_num_buf, 1, 1, f);
}
void cw_arg(struct FILE *f, int n, int k)
{
    cw_str(f, "zhan[sp + ");
    cw_int(f, n - 1 - k);
    cw_str(f, "]");
}
int run_c_backend(struct target_mod_t *mod, char *out_name, int arg_count, char **argv)
{
    struct FILE *f;
    int i, op, arg, total_slots, k, n;
    char *mark, *asked;
    total_slots = mod->code_slots;
    f = fopen(out_name, "wb");
    if (!f) { printf("cannot create the C file %s\n", out_name); return -1; }
    cw_num_buf = malloc(2);
    mark = malloc(total_slots);
    asked = malloc(total_slots);
    if (!cw_num_buf || !mark || !asked) { printf("c backend: out of memory\n"); exit(-1); }
    memset(mark, 0, total_slots);
    memset(asked, 0, total_slots);
    mark[mod->entry_slot] = 1;
    i = 1;
    while (i < total_slots)
    {
        op = mod->code[i];
        if (op == jmp || op == jmp_sub || op == jmp_zero || op == jmp_nz) { mark[mod->code[i + 1]] = 1; if (op == jmp_sub) mark[i + 2] = 1; i = i + 2; }
        else if (op == ld_fn) { mark[mod->code[i + 1]] = 1; i = i + 2; }
        else if (op == jmp_acc) { mark[i + 2] = 1; i = i + 2; }
        else { i = i + IR_SLOT_W(op); }
    }

    cw_str(f, "#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n#include <fcntl.h>\n#ifdef _MSC_VER\n#include <io.h>\n#endif\n");

    cw_str(f, "static char shuju["); cw_int(f, mod->data_len + 1); cw_str(f, "] = {");
    k = 0;
    while (k < mod->data_len) { cw_int(f, mod->data[k] & 255); cw_str(f, ","); ++k; }
    cw_str(f, "0};\nstatic int zhan["); cw_int(f, VM_SLOTS); cw_str(f, "];\nstatic int acc;\n");
    cw_str(f, "int main(int argc, char **argv)\n{\nint sp, fp, ret, tmp;\n");
    cw_str(f, "sp = "); cw_int(f, VM_SLOTS); cw_str(f, ";\nfp = 0;\nzhan[--sp] = argc;\nzhan[--sp] = (int)argv;\nzhan[--sp] = 0;\n");
    cw_str(f, "goto L"); cw_int(f, mod->entry_slot); cw_str(f, ";\n");
    i = 1;
    while (i < total_slots)
    {
        op = mod->code[i];
        if (mark[i]) { cw_str(f, "L"); cw_int(f, i); cw_str(f, ":;\n"); }
        if (op >= OPEN && op <= CLRS)
        {
            n = mod->code[i + 2];
            switch (op)
            {
                case OPEN: cw_str(f, "acc = open((char*)"); cw_arg(f, n, 0); cw_str(f, ", "); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ");\n"); break;
                case READ: cw_str(f, "acc = read("); cw_arg(f, n, 0); cw_str(f, ", (char*)"); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ");\n"); break;
                case CREA: cw_str(f, "acc = creat((char*)"); cw_arg(f, n, 0); cw_str(f, ", "); cw_arg(f, n, 1); cw_str(f, ");\n"); break;
                case WRIT: cw_str(f, "acc = write("); cw_arg(f, n, 0); cw_str(f, ", (char*)"); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ");\n"); break;
                case LSEE: cw_str(f, "acc = lseek("); cw_arg(f, n, 0); cw_str(f, ", "); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ");\n"); break;
                case CLOS: cw_str(f, "acc = close("); cw_arg(f, n, 0); cw_str(f, ");\n"); break;
                case FOPE: cw_str(f, "acc = (int)fopen((char*)"); cw_arg(f, n, 0); cw_str(f, ", (char*)"); cw_arg(f, n, 1); cw_str(f, ");\n"); break;

                case FWRI: cw_str(f, "acc = fwrite((char*)"); cw_arg(f, n, 0); cw_str(f, ", "); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ", (FILE*)"); cw_arg(f, n, 3); cw_str(f, ");\n"); break;
                case FREA: cw_str(f, "acc = fread((char*)"); cw_arg(f, n, 0); cw_str(f, ", "); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ", (FILE*)"); cw_arg(f, n, 3); cw_str(f, ");\n"); break;

                case FCLO: cw_str(f, "acc = fclose((FILE*)"); cw_arg(f, n, 0); cw_str(f, ");\n"); break;
                case STRL: cw_str(f, "acc = strlen((char*)"); cw_arg(f, n, 0); cw_str(f, ");\n"); break;
                case PRTF:
                cw_str(f, "acc = printf((char*)"); cw_arg(f, n, 0);
                k = 1;
                while (k < n) { cw_str(f, ", "); cw_arg(f, n, k); ++k; }
                cw_str(f, ");\n");
                break;
                case MALC: cw_str(f, "acc = (int)malloc("); cw_arg(f, n, 0); cw_str(f, ");\n"); break;
                case MSET: cw_str(f, "acc = (int)memset((char*)"); cw_arg(f, n, 0); cw_str(f, ", "); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ");\n"); break;
                case MCMP: cw_str(f, "acc = memcmp((char*)"); cw_arg(f, n, 0); cw_str(f, ", (char*)"); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ");\n"); break;
                case REAL: cw_str(f, "acc = (int)realloc((void*)"); cw_arg(f, n, 0); cw_str(f, ", "); cw_arg(f, n, 1); cw_str(f, ");\n"); break;
                case FREE: cw_str(f, "free((void*)"); cw_arg(f, n, 0); cw_str(f, ");\nacc = 0;\n"); break;
                case MCPY: cw_str(f, "acc = (int)memcpy((void*)"); cw_arg(f, n, 0); cw_str(f, ", (void*)"); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ");\n"); break;
                case SCPY: cw_str(f, "acc = (int)strcpy((char*)"); cw_arg(f, n, 0); cw_str(f, ", (char*)"); cw_arg(f, n, 1); cw_str(f, ");\n"); break;
                case SNCP: cw_str(f, "acc = (int)strncpy((char*)"); cw_arg(f, n, 0); cw_str(f, ", (char*)"); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ");\n"); break;
                case SCMP: cw_str(f, "acc = strcmp((char*)"); cw_arg(f, n, 0); cw_str(f, ", (char*)"); cw_arg(f, n, 1); cw_str(f, ");\n"); break;
                case SNCM: cw_str(f, "acc = strncmp((char*)"); cw_arg(f, n, 0); cw_str(f, ", (char*)"); cw_arg(f, n, 1); cw_str(f, ", "); cw_arg(f, n, 2); cw_str(f, ");\n"); break;
                case SCAT: cw_str(f, "acc = (int)strcat((char*)"); cw_arg(f, n, 0); cw_str(f, ", (char*)"); cw_arg(f, n, 1); cw_str(f, ");\n"); break;
                case SRCH: cw_str(f, "acc = (int)strrchr((char*)"); cw_arg(f, n, 0); cw_str(f, ", "); cw_arg(f, n, 1); cw_str(f, ");\n"); break;
                case SCHR: cw_str(f, "acc = (int)strchr((char*)"); cw_arg(f, n, 0); cw_str(f, ", "); cw_arg(f, n, 1); cw_str(f, ");\n"); break;
                case SDUP: cw_str(f, "acc = (int)strdup((char*)"); cw_arg(f, n, 0); cw_str(f, ");\n"); break;
                case EXIT: cw_str(f, "exit("); cw_arg(f, n, 0); cw_str(f, ");\n"); break;
            }
            i = i + 1;
        }
        else
        {
            switch (op)
            {
                case ld_local: cw_str(f, "acc = (int)&zhan[fp + ("); cw_int(f, mod->code[i + 1]); cw_str(f, ")];\n"); i = i + 2; break;
                case ld_all: cw_str(f, "acc = "); cw_int(f, mod->code[i + 1]); cw_str(f, ";\n"); i = i + 2; break;
                case ld_addr: cw_str(f, "acc = (int)(shuju + "); cw_int(f, mod->code[i + 1]); cw_str(f, ");\n"); i = i + 2; break;
                case ld_fn: cw_str(f, "acc = "); cw_int(f, mod->code[i + 1]); cw_str(f, ";\n"); i = i + 2; break;
                case jmp: cw_str(f, "goto L"); cw_int(f, mod->code[i + 1]); cw_str(f, ";\n"); i = i + 2; break;
                case jmp_sub: cw_str(f, "zhan[--sp] = "); cw_int(f, i + 2); cw_str(f, ";\ngoto L"); cw_int(f, mod->code[i + 1]); cw_str(f, ";\n"); i = i + 2; break;
                case jmp_acc: cw_str(f, "zhan[--sp] = "); cw_int(f, i + 2); cw_str(f, ";\nret = acc;\ngoto jianjie;\n"); i = i + 2; break;
                case jmp_zero: cw_str(f, "if (!acc) goto L"); cw_int(f, mod->code[i + 1]); cw_str(f, ";\n"); i = i + 2; break;
                case jmp_nz: cw_str(f, "if (acc) goto L"); cw_int(f, mod->code[i + 1]); cw_str(f, ";\n"); i = i + 2; break;
                case enter_sub: cw_str(f, "zhan[--sp] = fp;\nfp = sp;\nsp = sp - "); cw_int(f, mod->code[i + 1]); cw_str(f, ";\n"); i = i + 2; break;
                case stack_skip: cw_str(f, "sp = sp + "); cw_int(f, mod->code[i + 1]); cw_str(f, ";\n"); i = i + 2; break;
                case exit_sub: cw_str(f, "sp = fp;\nfp = zhan[sp++];\nret = zhan[sp++];\ngoto fenfa;\n"); i = i + 1; break;
                case ld_int: case ld32: case ld64: cw_str(f, "acc = *(int*)acc;\n"); i = i + 1; break;
                case ld8: cw_str(f, "acc = *(unsigned char*)acc;\n"); i = i + 1; break;
                case ld16: cw_str(f, "acc = *(unsigned short*)acc;\n"); i = i + 1; break;
                case ld_ch: cw_str(f, "acc = *(char*)acc;\n"); i = i + 1; break;
                case st_int: case st32: cw_str(f, "*(int*)zhan[sp++] = acc;\n"); i = i + 1; break;
                case st8: cw_str(f, "*(unsigned char*)zhan[sp++] = acc;\n"); i = i + 1; break;
                case st16: cw_str(f, "*(unsigned short*)zhan[sp++] = acc;\n"); i = i + 1; break;
                case st64: cw_str(f, "*(long long*)zhan[sp++] = acc;\n"); i = i + 1; break;
                case st_ch: cw_str(f, "tmp = zhan[sp++];\n*(char*)tmp = acc;\nacc = *(char*)tmp;\n"); i = i + 1; break;
                case op_push: cw_str(f, "zhan[--sp] = acc;\n"); i = i + 1; break;
                case op_bor: cw_str(f, "acc = zhan[sp++] | acc;\n"); i = i + 1; break;
                case op_bxor: cw_str(f, "acc = zhan[sp++] ^ acc;\n"); i = i + 1; break;
                case op_band: cw_str(f, "acc = zhan[sp++] & acc;\n"); i = i + 1; break;
                case op_eq: cw_str(f, "acc = zhan[sp++] == acc;\n"); i = i + 1; break;
                case op_ne: cw_str(f, "acc = zhan[sp++] != acc;\n"); i = i + 1; break;
                case op_lt: cw_str(f, "acc = zhan[sp++] < acc;\n"); i = i + 1; break;
                case op_gt: cw_str(f, "acc = zhan[sp++] > acc;\n"); i = i + 1; break;
                case op_le: cw_str(f, "acc = zhan[sp++] <= acc;\n"); i = i + 1; break;
                case op_ge: cw_str(f, "acc = zhan[sp++] >= acc;\n"); i = i + 1; break;
                case op_shl: cw_str(f, "acc = zhan[sp++] << acc;\n"); i = i + 1; break;
                case op_shr: cw_str(f, "acc = zhan[sp++] >> acc;\n"); i = i + 1; break;
                case op_add: cw_str(f, "acc = zhan[sp++] + acc;\n"); i = i + 1; break;
                case op_sub: cw_str(f, "acc = zhan[sp++] - acc;\n"); i = i + 1; break;
                case op_mul: cw_str(f, "acc = zhan[sp++] * acc;\n"); i = i + 1; break;
                case op_div: cw_str(f, "acc = zhan[sp++] / acc;\n"); i = i + 1; break;
                case op_mod: cw_str(f, "acc = zhan[sp++] % acc;\n"); i = i + 1; break;
                default: printf("c backend: slot %d has unknown opcode %d\n", i, op); free(mark); free(asked); free(cw_num_buf); fclose(f); return -1;
            }
        }
    }
cw_str(f, "fenfa:\nswitch (ret)\n{\n");
i = 1;
while (i < total_slots)
        {
                op = mod->code[i];
        if (op == jmp_sub || op == jmp_acc)
        {
            arg = i + 2;
            if (!asked[arg])
            {
                asked[arg] = 1;
                cw_str(f, "case "); cw_int(f, arg); cw_str(f, ": goto L"); cw_int(f, arg); cw_str(f, ";\n");
            }
            i = i + 2;
        }
        else { i = i + IR_SLOT_W(op); }
        }
    cw_str(f, "default: return acc;\n}\n");
    memset(asked, 0, total_slots);
    cw_str(f, "jianjie:\nswitch (ret)\n{\n");
    i = 1;
    while (i < total_slots)
            {
                    op = mod->code[i];
            if (op == ld_fn)
            {
                arg = mod->code[i + 1];
                if (!asked[arg])
                {
                    asked[arg] = 1;
                    cw_str(f, "case "); cw_int(f, arg); cw_str(f, ": goto L"); cw_int(f, arg); cw_str(f, ";\n");
                }
                i = i + 2;
            }
            else { i = i + IR_SLOT_W(op); }
            }
    cw_str(f, "default: return acc;\n}\n}\n");
    fclose(f);
    free(mark);
    free(asked);
    free(cw_num_buf);
    return 0;
}

void init_shared_meta()
{
    if (!(g_opname = malloc((jmp_acc + 1) * sizeof(char *)))) { printf("cannot allocate the opcode array (malloc)\n"); exit(-1); }

    g_opname[ld_local] = "LDLOC"; g_opname[ld_all] = "LDALL"; g_opname[jmp] = "Jmp"; g_opname[jmp_sub] = "Jsr";
    g_opname[jmp_zero] = "Jz"; g_opname[jmp_nz] = "Jnz"; g_opname[enter_sub] = "Enter"; g_opname[stack_skip] = "Pop";
    g_opname[exit_sub] = "Leave"; g_opname[ld_int] = "LDI"; g_opname[ld8]  = "LD8"; g_opname[ld16] = "LD16";
    g_opname[ld32] = "LD32"; g_opname[ld64] = "LD64"; g_opname[ld_ch] = "LDCH"; g_opname[st_int] = "STI";
    g_opname[st8]  = "ST8"; g_opname[st16] = "ST16"; g_opname[st32] = "ST32"; g_opname[st64] = "ST64";
    g_opname[st_ch] = "STCH"; g_opname[op_push] = "Push"; g_opname[op_bor] = "Or"; g_opname[op_bxor] = "Xor";
    g_opname[op_band] = "And"; g_opname[op_eq] = "Eq"; g_opname[op_ne] = "Ne"; g_opname[op_lt] = "Lt";
    g_opname[op_gt] = "Gt"; g_opname[op_le] = "Le"; g_opname[op_ge] = "Ge"; g_opname[op_shl] = "Shl";
    g_opname[op_shr] = "Shr"; g_opname[op_add] = "Add"; g_opname[op_sub] = "Sub"; g_opname[op_mul] = "Mul";
    g_opname[op_div] = "Div"; g_opname[op_mod] = "Mod"; g_opname[OPEN] = "OPEN"; g_opname[READ] = "READ";
    g_opname[CREA] = "CREA"; g_opname[WRIT] = "WRIT"; g_opname[LSEE] = "LSEE"; g_opname[CLOS] = "CLOS";
    g_opname[FOPE] = "FOPE"; g_opname[FWRI] = "FWRI"; g_opname[FREA] = "FREA"; g_opname[FCLO] = "FCLO";
    g_opname[STRL] = "STRL"; g_opname[PRTF] = "PRTF"; g_opname[MALC] = "MALC"; g_opname[MSET] = "MSET";
    g_opname[MCMP] = "MCMP"; g_opname[REAL] = "REAL"; g_opname[FREE] = "FREE"; g_opname[MCPY] = "MCPY";
    g_opname[SCPY] = "SCPY"; g_opname[SNCP] = "SNCP"; g_opname[SCMP] = "SCMP"; g_opname[SNCM] = "SNCM";
    g_opname[SCAT] = "SCAT"; g_opname[SRCH] = "SRCH"; g_opname[SCHR] = "SCHR"; g_opname[SDUP] = "SDUP";
    g_opname[EXIT] = "EXIT"; g_opname[GETK] = "GETK"; g_opname[HBIT] = "HBIT"; g_opname[CLRS] = "CLRS"; g_opname[ld_addr] = "LDA";   g_opname[ld_fn] = "LDFN";  g_opname[jmp_acc] = "JmpAcc";

    g_sys_argc = malloc((jmp_acc + 1) * sizeof(int));
    memset(g_sys_argc, 0, (jmp_acc + 1) * sizeof(int));
    g_sys_argc[OPEN] = 3; g_sys_argc[READ] = 3; g_sys_argc[CREA] = 2; g_sys_argc[WRIT] = 3;
    g_sys_argc[LSEE] = 3; g_sys_argc[CLOS] = 1; g_sys_argc[FOPE] = 2; g_sys_argc[FWRI] = 4;
    g_sys_argc[FREA] = 4; g_sys_argc[FCLO] = 1; g_sys_argc[STRL] = 1; g_sys_argc[PRTF] = -1;
    g_sys_argc[MALC] = 1; g_sys_argc[MSET] = 3; g_sys_argc[MCMP] = 3; g_sys_argc[REAL] = 2;
    g_sys_argc[FREE] = 1; g_sys_argc[MCPY] = 3; g_sys_argc[SCPY] = 2; g_sys_argc[SNCP] = 3;
    g_sys_argc[SCMP] = 2; g_sys_argc[SNCM] = 3; g_sys_argc[SCAT] = 2; g_sys_argc[SRCH] = 2;
    g_sys_argc[SCHR] = 2; g_sys_argc[SDUP] = 1; g_sys_argc[EXIT] = 1; g_sys_argc[GETK] = 0; g_sys_argc[HBIT] = 0; g_sys_argc[CLRS] = 1;
}

void compiler_init()
{
    src_buf_size = VM_SLOTS * sizeof(int);

    if (!(g_sym_tail = g_symtab = malloc(src_buf_size))) { printf("cannot allocate %d bytes for the symbol table (malloc)\n", src_buf_size); exit(-1); }
    if (!(g_code_base = l_g_code = g_code = malloc(src_buf_size))) { printf("cannot allocate %d bytes for the code section (malloc)\n", src_buf_size); exit(-1); }
    if (!(g_data_base = g_data = malloc(src_buf_size))) { printf("cannot allocate %d bytes for the data section (malloc)\n", src_buf_size); exit(-1); }
    if (!(g_stack_top = malloc(src_buf_size))) { printf("cannot allocate %d bytes for the stack (malloc)\n", src_buf_size); exit(-1); }
    if (!(g_dt_size = malloc(DT_PTR * sizeof(int)))) { printf("cannot allocate the type size array (malloc)\n"); exit(-1); }
    if (!(g_member_list = malloc(DT_PTR * sizeof(struct member_t *)))) { printf("cannot allocate the struct member list (malloc)\n"); exit(-1); }
    if (!(g_word_buf = malloc(IDENT_MAX))) { printf("cannot allocate the word buffer (malloc)\n"); exit(-1); }
    if (!(g_str_buf = malloc(src_buf_size))) { printf("cannot allocate the string buffer (malloc)\n"); exit(-1); }
    if (!(g_classes = malloc(DT_PTR * sizeof(struct class_t)))) { printf("cannot allocate the class info array (malloc)\n"); exit(-1); }

    memset(g_word_buf, 0, IDENT_MAX);
    memset(g_symtab,0, src_buf_size);   memset(g_code,0, src_buf_size);  memset(g_data, 0, src_buf_size);
    memset(g_dt_size,   0, DT_PTR * sizeof(int));
    memset(g_member_list, 0, DT_PTR * sizeof(struct member_t *));
    memset(g_classes, 0, DT_PTR * sizeof(struct class_t));

    init_shared_meta();

}

void init_default_frontend()
{
    g_labels = ((void *)0); g_func_patches = ((void *)0);

    sym_add_keyword(KW_BREAK,"break");
    sym_add_keyword(KW_CASE,"case");
    sym_add_keyword(KW_CHAR,"char");
    sym_add_keyword(KW_UINT8,"uint8_t");
    sym_add_keyword(KW_UINT16,"uint16_t");
    sym_add_keyword(KW_UINT32,"uint32_t");
    sym_add_keyword(KW_UINT64,"uint64_t");
    sym_add_keyword(KW_DEFAULT,"default");
    sym_add_keyword(KW_ELSE,"else");
    sym_add_keyword(KW_ENUM,"enum");
    sym_add_keyword(KW_IF,"if");
    sym_add_keyword(KW_INT,"int");
    sym_add_keyword(KW_RETURN,"return");
    sym_add_keyword(KW_SIZEOF,"sizeof");
    sym_add_keyword(KW_STRUCT,"struct");
    sym_add_keyword(KW_CLASS,"class");
    sym_add_keyword(KW_EXTERN,"extern");
    sym_add_keyword(KW_NEW,"new");
    sym_add_keyword(KW_SWITCH,"switch");
    sym_add_keyword(KW_GOTO,"goto");
    sym_add_keyword(KW_WHILE,"while");
    sym_add_keyword(KW_CHAR,"void");

    sym_add_sysfunc(OPEN, "open");     sym_add_sysfunc(READ, "read");   sym_add_sysfunc(CREA, "creat");
    sym_add_sysfunc(WRIT, "write");    sym_add_sysfunc(LSEE, "lseek");  sym_add_sysfunc(CLOS, "close");
    sym_add_sysfunc(FOPE, "fopen");    sym_add_sysfunc(FWRI, "fwrite"); sym_add_sysfunc(FREA, "fread");
    sym_add_sysfunc(FCLO, "fclose");   sym_add_sysfunc(STRL, "strlen"); sym_add_sysfunc(PRTF, "printf");
    sym_add_sysfunc(MALC, "malloc");   sym_add_sysfunc(MSET, "memset"); sym_add_sysfunc(MCMP, "memcmp");
    sym_add_sysfunc(REAL, "realloc");  sym_add_sysfunc(FREE, "free");   sym_add_sysfunc(MCPY, "memcpy");
    sym_add_sysfunc(SCPY, "strcpy");   sym_add_sysfunc(SNCP, "strncpy");sym_add_sysfunc(SCMP, "strcmp");
    sym_add_sysfunc(SNCM, "strncmp");  sym_add_sysfunc(SCAT, "strcat"); sym_add_sysfunc(SRCH, "strrchr");
    sym_add_sysfunc(SCHR, "strchr");   sym_add_sysfunc(SDUP, "strdup"); sym_add_sysfunc(EXIT, "exit");   sym_add_sysfunc(GETK, "_getch");   sym_add_sysfunc(HBIT, "_kbhit");  sym_add_sysfunc(CLRS, "system");

    sym_add_token("main"); sym_main = g_sym_tail;
    sym_add_token("start"); sym_start = g_sym_tail;
    sym_add_token("self"); sym_self = g_sym_tail;

    g_next_dt = 0;
    g_dt_size[g_next_dt++] = sizeof(char);
    g_dt_size[g_next_dt++] = 1;
    g_dt_size[g_next_dt++] = 2;
    g_dt_size[g_next_dt++] = 4;
    g_dt_size[g_next_dt++] = 8;
    g_dt_size[g_next_dt++] = sizeof(int);
    g_dt_size[g_next_dt++] = sizeof(int);

    g_ast = node_new(ND_PROGRAM, "Program");
}

void dump_symtab()
{
    struct sym_t *sym; sym = g_symtab;
    while (sym < g_sym_tail){printf("code %d, hash %d, string %s\n", sym->tok_id, sym->hash, sym->str);sym++;}
}
int is_ir_file(char *nm)
{
    int len;
    char c;
    len = strlen(nm);
    if (len < 4 || nm[len - 4] != '.') return 0;
    c = nm[len - 3]; if (c == 'Z') c = 'z';
    if (c != 'z') return 0;
    c = nm[len - 2]; if (c == 'I') c = 'i';
    if (c != 'i') return 0;
    c = nm[len - 1]; if (c == 'R') c = 'r';
    return c == 'r';
}

int run_source_frontend(char *input_file)
{
    int fd, file_size;
    init_default_frontend();
    if ((fd = open(input_file, 0, 0644)) < 0) { printf("cannot open file (%s)\n", input_file); return -1; }
    if (!(l_g_src_ptr = g_src_ptr = malloc(src_buf_size))) { printf("cannot allocate %d bytes for the source buffer\n", src_buf_size); return -1; }
    if ((file_size = read(fd, g_src_ptr, src_buf_size - 1)) <= 0) { printf("read() returned %d bytes\n", file_size); return -1; }
    if (file_size >= src_buf_size - 1) { printf("source file exceeds the %d byte limit\n", src_buf_size - 1); return -1; }
    g_src_ptr[file_size] = 0;
    close(fd);
    g_line = 1;
    lex_next();
    parse_program();
    if (g_print_ast) print_ast(g_ast, 0);
    sem_analyze(g_ast);
    gen_vm_code(g_ast);
    free_ast(g_ast);
    g_ast = ((void *)0);
    free(l_g_src_ptr);
    l_g_src_ptr = g_src_ptr = ((void *)0);
    if (sym_main->addr)
    {
        g_entry_slot = ((int)sym_main->addr - (int)g_code_base) / sizeof(int);
    }
    else if (sym_start->addr)
    {
        g_entry_slot = ((int)sym_start->addr - (int)g_code_base) / sizeof(int);
    }
    else
    {
        printf("the entry function start()/main() is not defined\n");
        return -1;
    }
    ir_normalize();
    return 0;
}

int main(int arg_count, char **argv)
{
    int arg_pos;
    char *input_file;
    char *c_out_name;

    g_project_name = "Zao";
    g_version = "1.0";
    g_copyright = "(C) 2026 Zao Language Works";
    g_project_info = "Usage: lang -t pe -o out.exe src.c\n";
    if (g_backend == TGT_ELF)
    {
        printf("the ELF backend is not implemented yet, use -t c to emit C source instead\n");
        return -1;
    }
    input_file = 0; arg_pos = -1; g_frontend = -1;
    --arg_count; ++argv;
    i = 0;
    while (i < arg_count)
    {
        if (argv[i][0] == '-')
        {
            if (argv[i][1] == 's') g_print_src = 1;
            else if (argv[i][1] == 'd') g_print_ins = 1;
            else if (argv[i][1] == 'a') g_print_ast = 1;
            else if (argv[i][1] == 'p') g_backend = TGT_PE;
            else if (argv[i][1] == 'O') g_optimize = 1;
            else if (argv[i][1] == 't' && i + 1 < arg_count)
            {
                ++i;
                if (strcmp(argv[i], "vm") == 0) g_backend = TGT_VM;
                else if (strcmp(argv[i], "pe") == 0) g_backend = TGT_PE;
                else if (strcmp(argv[i], "elf") == 0) g_backend = TGT_ELF;
                else if (strcmp(argv[i], "c") == 0) g_backend = TGT_C;
                else { printf("unknown target: %s\n", argv[i]); return -1; }
            }
            else if (argv[i][1] == 't') { printf("option -t requires a target (vm|pe|c|elf)\n"); return -1; }
            else if (argv[i][1] == 'f' && i + 1 < arg_count)
            {
                ++i;
                if (strcmp(argv[i], "src") == 0) g_frontend = FRONT_DEFAULT;
                else if (strcmp(argv[i], "irx") == 0) g_frontend = FRONT_IR;
                else { printf("unknown frontend: %s\n", argv[i]); return -1; }
            }
            else if (argv[i][1] == 'f') { printf("option -f requires a frontend (src|irx)\n"); return -1; }
            else if (argv[i][1] == 'c' && i + 1 < arg_count) { g_ir_out_name = argv[i + 1]; ++i; }
            else if (argv[i][1] == 'c') { printf("option -c requires an output file name\n"); return -1; }
            else if (argv[i][1] == 'o' && i + 1 < arg_count) { g_out_name = argv[i + 1]; ++i; }
            else if (argv[i][1] == 'o') { printf("option -o requires an output file name\n"); return -1; }
            else
            {
                printf("unknown option: %s\n", argv[i]);
                return -1;
            }
        }else if (arg_pos < 0)
        {
            input_file = argv[i];
            arg_pos = i;
        }
        ++i;
    }
    if (arg_pos < 0)
    {
        printf("%s %s %s \n%s",g_project_name, g_version, g_copyright,g_project_info);
        return -1;
    }

    arg_count = arg_count - arg_pos; argv = argv + arg_pos;
    compiler_init();

    g_src_name = input_file;
    if (g_frontend < 0)
    {
        if (is_ir_file(input_file)) g_frontend = FRONT_IR;
        else g_frontend = FRONT_DEFAULT;
    }
    if (g_frontend == FRONT_IR)
    {
        load_ir(input_file);
    }
    else if (g_frontend == FRONT_DEFAULT)
    {
        if (run_source_frontend(input_file)) return -1;
    }
    else { printf("unknown frontend\n"); return -1; }

    if (g_optimize)
    {
        g_module = gen_module();
        verify_ir(g_module);
        free(g_module);
        ir_optimize();
    }
    g_module = gen_module();
    verify_ir(g_module);
    if (g_ir_out_name)
    {
        if (g_backend == TGT_PE || g_backend == TGT_C || g_out_name)
        { printf("note: -c takes precedence, only the IR file is emitted %s\n", g_ir_out_name); }
        save_ir(g_ir_out_name); return 0;
    }
    if (g_print_src) { print_ir(g_module); return 0; }
    if (g_out_name && g_backend == TGT_VM)
    { printf("note: -o only applies to -t pe/c; running on the VM emits no file\n"); }

    if (g_backend == TGT_PE)
    {
        return run_pe_backend(g_module, g_out_name, arg_count, argv);
    }
    if (g_backend == TGT_C)
    {
        c_out_name = g_out_name ? g_out_name : default_out_name(".c");
        i = run_c_backend(g_module, c_out_name, arg_count, argv);
        if (!g_out_name) free(c_out_name);
        return i;
    }
    if (g_backend == TGT_ELF)
    {
        printf("ELF backend not implemented\n");
        return -1;
    }
    if (g_backend == TGT_VM)
    {
        i = run_vm_backend(g_module, g_out_name, arg_count, argv);
        free(g_word_buf);
        return i;
    }
    printf("unknown backend\n");
    return -1;
}
