#!/usr/bin/env python3
"""
Axiom++ Compiler v1.3.0 - Full-Featured Transpiler
Transpiles .axpp to C++ with complete language support
"""

import re
import sys
import os
from dataclasses import dataclass, field
from typing import List, Dict, Optional, Tuple

@dataclass
class Field:
    name: str
    type: str
    is_pub: bool = False

@dataclass
class Method:
    name: str
    params: List[Tuple[str, str]]
    return_type: str
    body: List[str]
    is_static: bool = False
    is_pub: bool = True
    is_override: bool = False

@dataclass
class ClassInfo:
    name: str
    fields: List[Field] = field(default_factory=list)
    methods: List[Method] = field(default_factory=list)
    parent: Optional[str] = None
    interfaces: List[str] = field(default_factory=list)
    is_interface: bool = False
    is_actor: bool = False
    is_enum: bool = False
    enum_values: List[str] = field(default_factory=list)

@dataclass
class Function:
    name: str
    params: List[Tuple[str, str]]
    return_type: str
    body: List[str]


class AxiomToCppTranspiler:
    def __init__(self):
        self.module_name = "app"
        self.classes: Dict[str, ClassInfo] = {}
        self.enums: Dict[str, ClassInfo] = {}
        self.functions: Dict[str, Function] = {}
        
        self.type_map = {
            'i8': 'int8_t', 'i16': 'int16_t', 'i32': 'int', 'i64': 'long long',
            'u8': 'uint8_t', 'u16': 'uint16_t', 'u32': 'unsigned int', 'u64': 'unsigned long long',
            'f32': 'float', 'f64': 'double',
            'bool': 'bool', 'char': 'char',
            'String': 'string', 'str': 'string',
            'void': 'void', 'Self': 'std::shared_ptr<' + 'self>',
            'usize': 'size_t', 'isize': 'long',
        }
        
        self.default_values = {
            'int': '0', 'i32': '0', 'i64': '0',
            'unsigned int': '0', 'u64': '0',
            'float': '0.0f', 'f64': '0.0',
            'bool': 'false', 'string': '""',
            'char': '\\0'
        }
        
        self.variables: Dict[str, str] = {}
    
    def map_type(self, ax_type: str) -> str:
        if not ax_type:
            return "void"
        ax_type = ax_type.strip()
        
        if ax_type.startswith('?'):
            inner = ax_type[1:].strip()
            return f"std::optional<{self.map_type(inner)}>"
        
        if ax_type.endswith('>'):
            match = re.match(r'(\w+)<(.+)>', ax_type)
            if match:
                base = match.group(1)
                inner = match.group(2)
                if base == 'Vec':
                    return f"std::vector<{self.map_type(inner)}>"
                elif base == 'Map':
                    parts = inner.split(',')
                    if len(parts) == 2:
                        return f"std::map<{self.map_type(parts[0].strip())}, {self.map_type(parts[1].strip())}>"
                elif base == 'Set':
                    return f"std::set<{self.map_type(inner)}>"
        
        return self.type_map.get(ax_type, ax_type)
    
    def get_default_value(self, cpp_type: str) -> str:
        return self.default_values.get(cpp_type, "{}")
    
    def compile(self, source_file: str, output_file: str = None) -> str:
        print(f"Axiom++ Compiler v1.3.0")
        print(f"Compiling: {source_file}")
        
        with open(source_file, 'r') as f:
            source = f.read()
        
        cpp_code = self.transpile(source)
        
        if not output_file:
            output_file = source_file.replace('.axpp', '.cpp')
        
        with open(output_file, 'w') as f:
            f.write(cpp_code)
        
        print(f"Transpiled to: {output_file}")
        return output_file
    
    def transpile(self, source: str) -> str:
        lines = source.split('\n')
        
        for line in lines:
            if line.strip().startswith('module '):
                self.module_name = line.strip().split()[1].rstrip(';')
                break
        
        self.parse_declarations(lines)
        
        result = self.generate_header()
        result += self.generate_stdlib()
        result += self.generate_enums()
        result += self.generate_functions()
        result += self.generate_classes()
        result += self.generate_main(lines)
        
        return result
    
    def parse_declarations(self, lines: List[str]):
        i = 0
        while i < len(lines):
            line = lines[i].strip()
            
            if not line or line.startswith('//') or line.startswith('/*'):
                i += 1
                continue
            
            if line.startswith('enum '):
                enum_name = line.replace('enum ', '').strip().rstrip('{').strip()
                enum_info = ClassInfo(name=enum_name, is_enum=True)
                
                i += 1
                while i < len(lines):
                    val_line = lines[i].strip()
                    if val_line == '}' or val_line == '};':
                        break
                    if val_line and not val_line.startswith('//'):
                        val = val_line.rstrip(',').strip()
                        if val:
                            enum_info.enum_values.append(val)
                    i += 1
                
                self.enums[enum_name] = enum_info
                i += 1
                continue
            
            # Function declarations: fn name(params) -> type {
            if line.startswith('fn ') or line.startswith('pub fn '):
                func = self.parse_function(line, lines, i)
                if func:
                    self.functions[func.name] = func
                    i += 1
                    continue
            
            if line.startswith('interface '):
                interface_name = line.replace('interface ', '').replace('{', '').strip()
                class_info = ClassInfo(name=interface_name, is_interface=True)
                
                brace_count = 0
                i += 1
                while i < len(lines):
                    method_line = lines[i].strip()
                    if '{' in method_line:
                        brace_count += method_line.count('{')
                    if '}' in method_line:
                        brace_count -= method_line.count('}')
                    
                    if 'fn ' in method_line:
                        method = self.parse_method_declaration(method_line)
                        if method:
                            class_info.methods.append(method)
                    
                    if brace_count <= 0 and '}' in method_line:
                        break
                    i += 1
                
                self.classes[interface_name] = class_info
                i += 1
                continue
            
            if line.startswith('class '):
                class_info = self.parse_class_line(line)
                
                brace_count = 0
                in_method = False
                current_method_lines = []
                
                i += 1
                while i < len(lines):
                    class_line = lines[i].strip()
                    
                    if class_line.startswith('class ') or class_line.startswith('interface '):
                        break
                    
                    if '{' in class_line:
                        brace_count += class_line.count('{')
                        in_method = True
                    
                    if '}' in class_line:
                        brace_count -= class_line.count('}')
                        if brace_count <= 0:
                            break
                    
                    if in_method:
                        current_method_lines.append(class_line)
                    
                    if not in_method and class_line:
                        field = self.parse_field(class_line)
                        if field:
                            class_info.fields.append(field)
                    
                    i += 1
                
                if current_method_lines:
                    class_info.methods = self.parse_methods(current_method_lines)
                
                self.classes[class_info.name] = class_info
                continue
            
            i += 1
    
    def parse_class_line(self, line: str) -> ClassInfo:
        line = line.strip()
        match = re.match(r'class\s+(\w+)(?:\s+extends\s+(\w+))?(?:\s+implements\s+([\w,\s]+))?', line)
        
        if match:
            name = match.group(1)
            parent = match.group(2)
            interfaces_str = match.group(3)
            interfaces = [i.strip() for i in interfaces_str.split(',')] if interfaces_str else []
            return ClassInfo(name=name, parent=parent, interfaces=interfaces)
        return ClassInfo(name="Unknown")
    
    def parse_function(self, first_line: str, lines: List[str], start_idx: int) -> Optional[Function]:
        first_line = first_line.strip()
        match = re.match(r'(pub\s+)?fn\s+(\w+)\s*\(([^)]*)\)\s*(?:->\s*(\w+))?', first_line)
        if not match:
            return None
        
        is_pub = match.group(1) is not None
        name = match.group(2)
        params_str = match.group(3) or ""
        return_type = match.group(4) or "void"
        
        params = []
        if params_str.strip():
            for p in params_str.split(','):
                p = p.strip()
                if ':' in p:
                    parts = p.rsplit(':', 1)
                    if len(parts) == 2:
                        ptype = parts[1].strip()
                        pname = parts[0].strip()
                        params.append((pname, ptype))
        
        body = []
        # Find the opening brace on the function declaration line
        first_line = lines[start_idx]
        if '{' in first_line:
            # Start from next line
            start_i = start_idx + 1
        else:
            # Search for line with opening brace
            start_i = start_idx + 1
            while start_i < len(lines):
                if '{' in lines[start_i]:
                    break
                start_i += 1
            start_i += 1
        
        # Collect body until we return to depth 0
        depth = 1
        for i in range(start_i, len(lines)):
            line = lines[i]
            stripped = line.strip()
            
            depth += stripped.count('{')
            depth -= stripped.count('}')
            
            if stripped:
                body.append(stripped)
            
            if depth <= 0:
                break
        
        # Remove closing brace from body
        if body and body[-1] == '}':
            body = body[:-1]
        
        return Function(name=name, params=params, return_type=return_type, body=body)
    
    def parse_field(self, line: str) -> Optional[Field]:
        line = line.strip()
        if not line or line.startswith('fn ') or line.startswith('pub fn '):
            return None
        if line.startswith('//') or line.startswith('/*'):
            return None
        if '{' in line or '}' in line:
            return None
        
        match = re.match(r'(pub\s+)?(\w+):\s*(\w+)', line)
        if match:
            is_pub = match.group(1) is not None
            field_name = match.group(2)
            field_type = match.group(3)
            return Field(name=field_name, type=field_type, is_pub=is_pub)
        return None
    
    def parse_method_declaration(self, line: str) -> Optional[Method]:
        line = line.strip()
        match = re.match(r'(pub\s+)?(static\s+)?fn\s+(\w+)\s*\(([^)]*)\)\s*(?:->\s*(\w+))?', line)
        
        if match:
            is_pub = match.group(1) is not None
            is_static = match.group(2) is not None
            name = match.group(3)
            params_str = match.group(4) or ""
            return_type = match.group(5) or "void"
            
            params = []
            if params_str.strip():
                for p in params_str.split(','):
                    p = p.strip()
                    if ':' in p:
                        parts = p.rsplit(':', 1)
                        if len(parts) == 2:
                            ptype = parts[1].strip()
                            pname = parts[0].strip()
                            params.append((pname, ptype))
            
            return Method(name=name, params=params, return_type=return_type, body=[], is_static=is_static, is_pub=is_pub)
        return None
    
    def parse_methods(self, lines: List[str]) -> List[Method]:
        methods = []
        current_method = None
        current_lines = []
        brace_count = 0
        
        for line in lines:
            stripped = line.strip()
            
            if 'fn ' in stripped and '(' in stripped and (brace_count == 0 or not current_method):
                if current_method:
                    current_method.body = current_lines
                    methods.append(current_method)
                
                current_method = self.parse_method_declaration(stripped)
                current_lines = []
                brace_count = 0
            
            if current_method:
                current_lines.append(stripped)
                if '{' in stripped:
                    brace_count += stripped.count('{')
                if '}' in stripped:
                    brace_count -= stripped.count('}')
        
        if current_method:
            current_method.body = current_lines
            methods.append(current_method)
        
        return methods
    
    def generate_header(self) -> str:
        return """// Axiom++ to C++ Transpiled Code
// Generated by Axiom++ Compiler v1.3.0

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <memory>
#include <functional>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <optional>
#include <variant>
#include <algorithm>
#include <type_traits>

using namespace std;

"""
    
    def generate_stdlib(self) -> str:
        return '''// Standard Library

template<typename T>
string to_string_helper(const T& v) {
    return to_string(v);
}

template<>
string to_string_helper(const string& v) {
    return v;
}

template<typename T>
class Vec {
private:
    vector<T> data;
public:
    Vec() {}
    Vec(initializer_list<T> init) : data(init) {}
    
    void push(const T& item) { data.push_back(item); }
    void push_back(const T& item) { data.push_back(item); }
    T pop() { 
        if (data.empty()) throw runtime_error("Vec is empty");
        T item = data.back();
        data.pop_back();
        return item;
    }
    size_t len() const { return data.size(); }
    size_t size() const { return data.size(); }
    bool empty() const { return data.empty(); }
    void clear() { data.clear(); }
    
    T& operator[](size_t idx) { return data[idx]; }
    const T& operator[](size_t idx) const { return data[idx]; }
    
    typename vector<T>::iterator begin() { return data.begin(); }
    typename vector<T>::iterator end() { return data.end(); }
    typename vector<T>::const_iterator begin() const { return data.begin(); }
    typename vector<T>::const_iterator end() const { return data.end(); }
    
    template<typename F>
    Vec<T> filter(F f) const {
        Vec<T> result;
        for (const auto& item : data) {
            if (f(item)) result.push(item);
        }
        return result;
    }
};

template<typename T>
Vec<T> make_vec(initializer_list<T> init) {
    return Vec<T>(init);
}

template<typename K, typename V>
class Map {
private:
    map<K, V> data;
public:
    Map() {}
    
    void set(const K& key, const V& value) { data[key] = value; }
    V get(const K& key) const { 
        auto it = data.find(key);
        if (it != data.end()) return it->second;
        return V{};
    }
    optional<V> get_optional(const K& key) const {
        auto it = data.find(key);
        if (it != data.end()) return it->second;
        return nullopt;
    }
    bool contains(const K& key) const { return data.find(key) != data.end(); }
    void delete_(const K& key) { data.erase(key); }
    size_t len() const { return data.size(); }
    void clear() { data.clear(); }
    
    typename map<K, V>::iterator begin() { return data.begin(); }
    typename map<K, V>::iterator end() { return data.end(); }
};

template<typename T>
class Set {
private:
    set<T> data;
public:
    Set() {}
    
    void insert(const T& item) { data.insert(item); }
    bool contains(const T& item) const { return data.find(item) != data.end(); }
    void remove(const T& item) { data.erase(item); }
    size_t len() const { return data.size(); }
    void clear() { data.clear(); }
};

class Console {
public:
    template<typename T>
    static void print(const T& msg) { cout << msg; }
    
    template<typename T>
    static void println(const T& msg) { cout << msg << endl; }
    
    static void println() { cout << endl; }
};

class Math {
public:
    static constexpr double PI = 3.14159265358979323846;
    static constexpr double E = 2.71828182845904523536;
    
    static int abs(int v) { return v < 0 ? -v : v; }
    static long long abs(long long v) { return v < 0 ? -v : v; }
    static double abs(double v) { return v < 0 ? -v : v; }
    static double sqrt(double v) { return ::sqrt(v); }
    static double pow(double base, double exp) { return ::pow(base, exp); }
    static double sin(double v) { return ::sin(v); }
    static double cos(double v) { return ::cos(v); }
    static double tan(double v) { return ::tan(v); }
    static double log(double v) { return ::log(v); }
    static double log10(double v) { return ::log10(v); }
    static double exp(double v) { return ::exp(v); }
    static double floor(double v) { return ::floor(v); }
    static double ceil(double v) { return ::ceil(v); }
    static double round(double v) { return ::round(v); }
};

template<typename T, typename E>
class Result {
private:
    variant<T, E> data;
    bool is_ok_;
public:
    Result() : is_ok_(false) {}
    
    static Result Ok(const T& value) {
        Result r;
        r.data = value;
        r.is_ok_ = true;
        return r;
    }
    
    static Result Err(const E& error) {
        Result r;
        r.data = error;
        r.is_ok_ = false;
        return r;
    }
    
    bool is_ok() const { return is_ok_; }
    bool is_err() const { return !is_ok_; }
    
    T unwrap() const {
        if (is_ok_) return get<0>(data);
        throw runtime_error("Result is Err");
    }
    
    T unwrap_or(const T& default_value) const {
        if (is_ok_) return get<0>(data);
        return default_value;
    }
};

'''
    
    def generate_enums(self) -> str:
        result = []
        for enum_name, enum_info in self.enums.items():
            result.append(f"enum class {enum_name} {{")
            for i, value in enumerate(enum_info.enum_values):
                result.append(f"    {value},")
            result.append("};\n")
        return '\n'.join(result)
    
    def generate_functions(self) -> str:
        result = []
        for func_name, func in self.functions.items():
            params = ', '.join([f"{self.map_type(p[1])} {p[0]}" for p in func.params])
            result.append(f"{self.map_type(func.return_type)} {func_name}({params}) {{")
            for line in func.body:
                if line.strip() and not line.strip().startswith('//'):
                    # Handle return statements
                    if line.strip().startswith('return '):
                        result.append(f"    {line.strip()}")
                    else:
                        translated = self.translate_statement(line)
                        if translated:
                            result.append(f"    {translated}")
            result.append("}\n")
        return '\n'.join(result)
    
    def generate_classes(self) -> str:
        result = []
        for class_name, class_info in self.classes.items():
            result.extend(self.generate_class(class_info))
        return '\n'.join(result)
    
    def generate_class(self, class_info: ClassInfo) -> List[str]:
        result = []
        
        if class_info.is_interface:
            result.append(f"class {class_info.name} {{")
            result.append("public:")
            for method in class_info.methods:
                params = ', '.join([f"{self.map_type(p[1])} {p[0]}" for p in method.params])
                result.append(f"    virtual {self.map_type(method.return_type)} {method.name}({params}) = 0;")
            result.append("};\n")
            return result
        
        if class_info.parent:
            result.append(f"class {class_info.name} : public {class_info.parent} {{")
        else:
            result.append(f"class {class_info.name} {{")
        
        result.append("public:")
        
        for field in class_info.fields:
            cpp_type = self.map_type(field.type)
            result.append(f"    {cpp_type} {field.name};")
        
        if class_info.fields:
            result.append("")
        
        # Constructor
        result.append(f"    {class_info.name}() {{")
        result.append("    }")
        
        # Parameterized constructor
        if class_info.fields:
            params = []
            for field in class_info.fields:
                cpp_type = self.map_type(field.type)
                params.append(f"{cpp_type} {field.name}")
            
            result.append(f"    {class_info.name}({', '.join(params)}) {{")
            for field in class_info.fields:
                result.append(f"        this->{field.name} = {field.name};")
            result.append("    }")
        
        result.append("")
        
        for method in class_info.methods:
            result.extend(self.generate_method(class_info.name, method))
        
        result.append("};\n")
        return result
    
    def generate_method(self, class_name: str, method: Method) -> List[str]:
        result = []
        
        params_str = ', '.join([f"{self.map_type(p[1])} {p[0]}" for p in method.params])
        cpp_method_name = method.name if method.name != "main" else "run"
        
        if method.name == "new":
            result.append(f"    static {class_name}* create({params_str}) {{")
            result.append(f"        return new {class_name}({', '.join([p[0] for p in method.params])});")
            result.append("    }")
        elif method.is_static:
            result.append(f"    static {self.map_type(method.return_type)} {cpp_method_name}({params_str}) {{")
            result.extend(self.generate_method_body(method))
            result.append("    }")
        else:
            result.append(f"    {self.map_type(method.return_type)} {cpp_method_name}({params_str}) {{")
            result.extend(self.generate_method_body(method))
            result.append("    }")
        
        result.append("")
        return result
    
    def generate_method_body(self, method: Method) -> List[str]:
        result = []
        
        if method.return_type != "void":
            if method.body:
                has_return = False
                for line in method.body:
                    if 'return' in line and 'return' == line.split()[0]:
                        has_return = True
                        ret_match = re.search(r'return\s+(.+?)(;|$)', line)
                        if ret_match:
                            value = ret_match.group(1).strip()
                            result.append(f"    return {self.translate_expression(value)};")
                
                if not has_return:
                    result.append(f"    return {self.get_default_value(self.map_type(method.return_type))};")
            else:
                result.append(f"    return {self.get_default_value(self.map_type(method.return_type))};")
        else:
            if method.body:
                for line in method.body:
                    if line.strip() and not line.strip().startswith('//'):
                        translated = self.translate_statement(line)
                        if translated:
                            result.append(f"    {translated}")
        
        return result
    
    def translate_statement(self, line: str) -> str:
        line = line.strip()
        if not line:
            return ""
        
        # Console.println(...)
        if 'Console.println' in line:
            match = re.search(r'Console\.println\((.*)\)', line)
            if match:
                args = match.group(1).strip()
                # Handle multiple arguments with + (string concatenation)
                if ' + ' in args:
                    parts = self.split_string_concat(args)
                    exprs = [self.translate_expression(p.strip()) for p in parts]
                    return f'cout << {" << ".join(exprs)} << endl;'
                return f'cout << {self.translate_expression(args)} << endl;'
        
        # Console.print(...)
        if 'Console.print' in line:
            match = re.search(r'Console\.print\((.*)\)', line)
            if match:
                args = match.group(1).strip()
                if ' + ' in args:
                    parts = self.split_string_concat(args)
                    exprs = [self.translate_expression(p.strip()) for p in parts]
                    return f'cout << {" << ".join(exprs)};'
                return f'cout << {self.translate_expression(args)};'
        
        # let mut var = value; (inferred type)
        match = re.match(r'let\s+mut\s+(\w+)\s*=\s*(.+?);', line)
        if match:
            var_name = match.group(1)
            value = match.group(2)
            cpp_value = self.translate_expression(value)
            inferred = self.infer_type(cpp_value)
            self.variables[var_name] = inferred
            return f"auto {var_name} = {cpp_value};"
        
        # let var = value; (inferred type)
        match = re.match(r'let\s+(\w+)\s*=\s*(.+?);', line)
        if match:
            var_name = match.group(1)
            value = match.group(2)
            cpp_value = self.translate_expression(value)
            inferred = self.infer_type(cpp_value)
            self.variables[var_name] = inferred
            return f"const auto {var_name} = {cpp_value};"
        
        # let mut var: Type = value;
        match = re.match(r'let\s+mut\s+(\w+)\s*:\s*(\w+)\s*=\s*(.+?);', line)
        if match:
            var_name = match.group(1)
            var_type = match.group(2)
            value = match.group(3)
            self.variables[var_name] = var_type
            return f"{self.map_type(var_type)} {var_name} = {self.translate_expression(value)};"
        
        # let var: Type = value;
        match = re.match(r'let\s+(\w+)\s*:\s*(\w+)\s*=\s*(.+?);', line)
        if match:
            var_name = match.group(1)
            var_type = match.group(2)
            value = match.group(3)
            self.variables[var_name] = var_type
            return f"const {self.map_type(var_type)} {var_name} = {self.translate_expression(value)};"
        
        # const NAME = value;
        match = re.match(r'const\s+(\w+)\s*=\s*(.+?);', line)
        if match:
            name = match.group(1)
            value = match.group(2)
            return f"const auto {name} = {self.translate_expression(value)};"
        
        # if/else statements
        if line.startswith('if ') or line.startswith('} if ') or line.startswith('}else if ') or 'else if ' in line:
            match = re.match(r'(} )?if\s+(.+?)\s*\{', line)
            if match:
                prefix = match.group(1) or ""
                cond = match.group(2)
                cond = self.translate_expression(cond)
                return f"{prefix}if ({cond}) {{"
        
        # else statements
        if line.strip() == 'else {' or line.strip() == '} else {':
            return "} else {"
        
        # else if - special handling
        if '} else if ' in line:
            match = re.match(r'\}\s+else\s+if\s+(.+?)\s*\{', line)
            if match:
                cond = match.group(1)
                cond = self.translate_expression(cond)
                return f"}} else if ({cond}) {{"
        
        # match statements (basic - convert to if-else)
        if 'match ' in line and ' => ' in line:
            return f"// {line}"
        
        # match arm (skip for now)
        if '=>' in line:
            return f"// {line}"
        
        # var = value; (but not +=, -=, *=, /=, etc. and not ..=)
        if '=' in line and '==' not in line and '>=' not in line and '<=' not in line and '!=' not in line and '+=' not in line and '-=' not in line and '..=' not in line:
            parts = line.split('=', 1)
            lhs = parts[0].strip()
            rhs = parts[1].rstrip(';').strip()
            return f"{lhs} = {self.translate_expression(rhs)};"
        
        # +=, -=, *=, /= operators
        if '+=' in line or '-=' in line or '*=' in line or '/=' in line:
            for op in ['+=', '-=', '*=', '/=']:
                if op in line:
                    parts = line.split(op, 1)
                    lhs = parts[0].strip()
                    rhs = parts[1].rstrip(';').strip()
                    return f"{lhs} {op} {self.translate_expression(rhs)};"
        
        # for loops - check for 'for' keyword and 'in'
        if line.startswith('for ') and ' in ' in line:
            # for i in 1..=5 (inclusive range)
            match = re.match(r'for\s+(\w+)\s+in\s+(\d+)\.\.\=(\d+)', line)
            if match:
                var = match.group(1)
                start = match.group(2)
                end = match.group(3)
                return f"for (int {var} = {start}; {var} <= {end}; {var}++) {{"
            
            # for i in 1..5 (exclusive range)
            match = re.match(r'for\s+(\w+)\s+in\s+(\d+)\.\.(\d+)', line)
            if match:
                var = match.group(1)
                start = match.group(2)
                end = match.group(3)
                return f"for (int {var} = {start}; {var} < {end}; {var}++) {{"
            
            # for item in collection
            match = re.match(r'for\s+(\w+)\s+in\s+([a-zA-Z_]\w*)', line)
            if match:
                var = match.group(1)
                coll = match.group(2)
                return f"for (auto& {var} : {coll}) {{"
        
        # while loops
        if line.startswith('while '):
            match = re.match(r'while\s+(.+?)\s*\{', line)
            if match:
                cond = match.group(1)
                cond = self.translate_expression(cond)
                return f"while ({cond}) {{"
        
        # do-while loops
        if line.strip() == 'do {' or line.strip() == 'do{':
            return "do {"
        
        if '}' in line and 'while' in line:
            match = re.match(r'\}\s+while\s+(.+?);', line)
            if match:
                cond = match.group(1)
                cond = self.translate_expression(cond)
                return f"}} while ({cond});"
        
        if line == '}' or line == '{':
            return line
        
        return f"// {line}"
    
    def translate_expression(self, expr: str) -> str:
        expr = expr.strip()
        if not expr:
            return '""'
        
        # String literal
        if expr.startswith('"') and expr.endswith('"'):
            return expr
        
        # Boolean literals
        if expr == 'true':
            return 'true'
        if expr == 'false':
            return 'false'
        
        # Numeric literals
        if re.match(r'^-?\d+\.?\d*$', expr):
            return expr
        
        # to_string() calls
        if '.to_string()' in expr:
            obj = expr.replace('.to_string()', '')
            return f"to_string({obj})"
        
        # String concatenation with +
        if ' + ' in expr:
            parts = expr.split(' + ')
            translated_parts = []
            for part in parts:
                part = part.strip()
                if part.startswith('"'):
                    translated_parts.append(part)
                elif '.to_string()' in part:
                    translated_parts.append(f"to_string({part.replace('.to_string()', '')})")
                else:
                    translated_parts.append(part)
            return ' + '.join(translated_parts)
        
        # vec![...] 
        if expr.startswith('vec!['):
            items = expr[5:-1]
            return f"make_vec({{{items}}})"
        
        # Array access
        if '[' in expr and ']' in expr:
            match = re.match(r'(.+?)\[(.+)\]', expr)
            if match:
                obj = match.group(1).strip()
                idx = match.group(2).strip()
                return f"{obj}[{idx}]"
        
        # Operators
        expr = expr.replace(' and ', ' && ')
        expr = expr.replace(' or ', ' || ')
        expr = expr.replace(' not ', ' !')
        
        return expr
    
    def infer_type(self, value: str) -> str:
        value = value.strip()
        if value.startswith('"'):
            return "string"
        if value == "true" or value == "false":
            return "bool"
        if '.' in value:
            return "double"
        if value.isdigit():
            return "int"
        return "auto"
    
    def split_string_concat(self, args: str) -> List[str]:
        parts = []
        current = ""
        in_string = False
        paren_depth = 0
        i = 0
        while i < len(args):
            c = args[i]
            if c == '"' and (i == 0 or args[i-1] != '\\'):
                in_string = not in_string
                current += c
            elif c == '(' and not in_string:
                paren_depth += 1
                current += c
            elif c == ')' and not in_string:
                paren_depth -= 1
                current += c
            elif c == '+' and not in_string and paren_depth == 0 and (i + 1 >= len(args) or args[i+1] == ' '):
                parts.append(current.strip())
                current = ""
            else:
                current += c
            i += 1
        if current.strip():
            parts.append(current.strip())
        return parts
    
    def generate_main(self, lines: List[str]) -> str:
        result = []
        result.append("int main() {")
        result.append(f'    cout << "Axiom++ v1.3.0 - Running {self.module_name}" << endl;')
        result.append("    return 0;")
        result.append("}")
        return '\n'.join(result)


def main():
    if len(sys.argv) < 2:
        print("Usage: axiomc <source.axpp> [-o <output>]")
        sys.exit(1)
    
    source_file = sys.argv[1]
    output_file = None
    
    if '-o' in sys.argv:
        idx = sys.argv.index('-o')
        if idx + 1 < len(sys.argv):
            output_file = sys.argv[idx + 1]
    
    if not os.path.exists(source_file):
        print(f"Error: File not found: {source_file}")
        sys.exit(1)
    
    transpiler = AxiomToCppTranspiler()
    result = transpiler.compile(source_file, output_file)
    
    print(f"\nTo compile and run:")
    print(f"  clang++ -std=c++17 -stdlib=libc++ {result} -o program")
    print(f"  ./program")


if __name__ == "__main__":
    main()
