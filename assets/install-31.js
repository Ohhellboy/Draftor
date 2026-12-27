var __create = Object.create;
var __defProp = Object.defineProperty;
var __getOwnPropDesc = Object.getOwnPropertyDescriptor;
var __getOwnPropNames = Object.getOwnPropertyNames;
var __getProtoOf = Object.getPrototypeOf;
var __hasOwnProp = Object.prototype.hasOwnProperty;
var __commonJS = (cb, mod) => function __require() {
  return mod || (0, cb[__getOwnPropNames(cb)[0]])((mod = { exports: {} }).exports, mod), mod.exports;
};
var __copyProps = (to, from, except, desc) => {
  if (from && typeof from === "object" || typeof from === "function") {
    for (let key of __getOwnPropNames(from))
      if (!__hasOwnProp.call(to, key) && key !== except)
        __defProp(to, key, { get: () => from[key], enumerable: !(desc = __getOwnPropDesc(from, key)) || desc.enumerable });
  }
  return to;
};
var __toESM = (mod, isNodeMode, target) => (target = mod != null ? __create(__getProtoOf(mod)) : {}, __copyProps(
  // If the importer is in node compatibility mode or this is not an ESM
  // file that has been converted to a CommonJS file using a Babel-
  // compatible transform (i.e. "__esModule" has not been set), then set
  // "default" to the CommonJS "module.exports" for node compatibility.
  isNodeMode || !mod || !mod.__esModule ? __defProp(target, "default", { value: mod, enumerable: true }) : target,
  mod
));

// node_modules/spark-md5/spark-md5.js
var require_spark_md5 = __commonJS({
  "node_modules/spark-md5/spark-md5.js"(exports, module) {
    (function(factory) {
      if (typeof exports === "object") {
        module.exports = factory();
      } else if (typeof define === "function" && define.amd) {
        define(factory);
      } else {
        var glob;
        try {
          glob = window;
        } catch (e) {
          glob = self;
        }
        glob.SparkMD5 = factory();
      }
    })(function(undefined2) {
      "use strict";
      var add32 = function(a, b) {
        return a + b & 4294967295;
      }, hex_chr = ["0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "a", "b", "c", "d", "e", "f"];
      function cmn(q, a, b, x, s, t) {
        a = add32(add32(a, q), add32(x, t));
        return add32(a << s | a >>> 32 - s, b);
      }
      function md5cycle(x, k) {
        var a = x[0], b = x[1], c = x[2], d = x[3];
        a += (b & c | ~b & d) + k[0] - 680876936 | 0;
        a = (a << 7 | a >>> 25) + b | 0;
        d += (a & b | ~a & c) + k[1] - 389564586 | 0;
        d = (d << 12 | d >>> 20) + a | 0;
        c += (d & a | ~d & b) + k[2] + 606105819 | 0;
        c = (c << 17 | c >>> 15) + d | 0;
        b += (c & d | ~c & a) + k[3] - 1044525330 | 0;
        b = (b << 22 | b >>> 10) + c | 0;
        a += (b & c | ~b & d) + k[4] - 176418897 | 0;
        a = (a << 7 | a >>> 25) + b | 0;
        d += (a & b | ~a & c) + k[5] + 1200080426 | 0;
        d = (d << 12 | d >>> 20) + a | 0;
        c += (d & a | ~d & b) + k[6] - 1473231341 | 0;
        c = (c << 17 | c >>> 15) + d | 0;
        b += (c & d | ~c & a) + k[7] - 45705983 | 0;
        b = (b << 22 | b >>> 10) + c | 0;
        a += (b & c | ~b & d) + k[8] + 1770035416 | 0;
        a = (a << 7 | a >>> 25) + b | 0;
        d += (a & b | ~a & c) + k[9] - 1958414417 | 0;
        d = (d << 12 | d >>> 20) + a | 0;
        c += (d & a | ~d & b) + k[10] - 42063 | 0;
        c = (c << 17 | c >>> 15) + d | 0;
        b += (c & d | ~c & a) + k[11] - 1990404162 | 0;
        b = (b << 22 | b >>> 10) + c | 0;
        a += (b & c | ~b & d) + k[12] + 1804603682 | 0;
        a = (a << 7 | a >>> 25) + b | 0;
        d += (a & b | ~a & c) + k[13] - 40341101 | 0;
        d = (d << 12 | d >>> 20) + a | 0;
        c += (d & a | ~d & b) + k[14] - 1502002290 | 0;
        c = (c << 17 | c >>> 15) + d | 0;
        b += (c & d | ~c & a) + k[15] + 1236535329 | 0;
        b = (b << 22 | b >>> 10) + c | 0;
        a += (b & d | c & ~d) + k[1] - 165796510 | 0;
        a = (a << 5 | a >>> 27) + b | 0;
        d += (a & c | b & ~c) + k[6] - 1069501632 | 0;
        d = (d << 9 | d >>> 23) + a | 0;
        c += (d & b | a & ~b) + k[11] + 643717713 | 0;
        c = (c << 14 | c >>> 18) + d | 0;
        b += (c & a | d & ~a) + k[0] - 373897302 | 0;
        b = (b << 20 | b >>> 12) + c | 0;
        a += (b & d | c & ~d) + k[5] - 701558691 | 0;
        a = (a << 5 | a >>> 27) + b | 0;
        d += (a & c | b & ~c) + k[10] + 38016083 | 0;
        d = (d << 9 | d >>> 23) + a | 0;
        c += (d & b | a & ~b) + k[15] - 660478335 | 0;
        c = (c << 14 | c >>> 18) + d | 0;
        b += (c & a | d & ~a) + k[4] - 405537848 | 0;
        b = (b << 20 | b >>> 12) + c | 0;
        a += (b & d | c & ~d) + k[9] + 568446438 | 0;
        a = (a << 5 | a >>> 27) + b | 0;
        d += (a & c | b & ~c) + k[14] - 1019803690 | 0;
        d = (d << 9 | d >>> 23) + a | 0;
        c += (d & b | a & ~b) + k[3] - 187363961 | 0;
        c = (c << 14 | c >>> 18) + d | 0;
        b += (c & a | d & ~a) + k[8] + 1163531501 | 0;
        b = (b << 20 | b >>> 12) + c | 0;
        a += (b & d | c & ~d) + k[13] - 1444681467 | 0;
        a = (a << 5 | a >>> 27) + b | 0;
        d += (a & c | b & ~c) + k[2] - 51403784 | 0;
        d = (d << 9 | d >>> 23) + a | 0;
        c += (d & b | a & ~b) + k[7] + 1735328473 | 0;
        c = (c << 14 | c >>> 18) + d | 0;
        b += (c & a | d & ~a) + k[12] - 1926607734 | 0;
        b = (b << 20 | b >>> 12) + c | 0;
        a += (b ^ c ^ d) + k[5] - 378558 | 0;
        a = (a << 4 | a >>> 28) + b | 0;
        d += (a ^ b ^ c) + k[8] - 2022574463 | 0;
        d = (d << 11 | d >>> 21) + a | 0;
        c += (d ^ a ^ b) + k[11] + 1839030562 | 0;
        c = (c << 16 | c >>> 16) + d | 0;
        b += (c ^ d ^ a) + k[14] - 35309556 | 0;
        b = (b << 23 | b >>> 9) + c | 0;
        a += (b ^ c ^ d) + k[1] - 1530992060 | 0;
        a = (a << 4 | a >>> 28) + b | 0;
        d += (a ^ b ^ c) + k[4] + 1272893353 | 0;
        d = (d << 11 | d >>> 21) + a | 0;
        c += (d ^ a ^ b) + k[7] - 155497632 | 0;
        c = (c << 16 | c >>> 16) + d | 0;
        b += (c ^ d ^ a) + k[10] - 1094730640 | 0;
        b = (b << 23 | b >>> 9) + c | 0;
        a += (b ^ c ^ d) + k[13] + 681279174 | 0;
        a = (a << 4 | a >>> 28) + b | 0;
        d += (a ^ b ^ c) + k[0] - 358537222 | 0;
        d = (d << 11 | d >>> 21) + a | 0;
        c += (d ^ a ^ b) + k[3] - 722521979 | 0;
        c = (c << 16 | c >>> 16) + d | 0;
        b += (c ^ d ^ a) + k[6] + 76029189 | 0;
        b = (b << 23 | b >>> 9) + c | 0;
        a += (b ^ c ^ d) + k[9] - 640364487 | 0;
        a = (a << 4 | a >>> 28) + b | 0;
        d += (a ^ b ^ c) + k[12] - 421815835 | 0;
        d = (d << 11 | d >>> 21) + a | 0;
        c += (d ^ a ^ b) + k[15] + 530742520 | 0;
        c = (c << 16 | c >>> 16) + d | 0;
        b += (c ^ d ^ a) + k[2] - 995338651 | 0;
        b = (b << 23 | b >>> 9) + c | 0;
        a += (c ^ (b | ~d)) + k[0] - 198630844 | 0;
        a = (a << 6 | a >>> 26) + b | 0;
        d += (b ^ (a | ~c)) + k[7] + 1126891415 | 0;
        d = (d << 10 | d >>> 22) + a | 0;
        c += (a ^ (d | ~b)) + k[14] - 1416354905 | 0;
        c = (c << 15 | c >>> 17) + d | 0;
        b += (d ^ (c | ~a)) + k[5] - 57434055 | 0;
        b = (b << 21 | b >>> 11) + c | 0;
        a += (c ^ (b | ~d)) + k[12] + 1700485571 | 0;
        a = (a << 6 | a >>> 26) + b | 0;
        d += (b ^ (a | ~c)) + k[3] - 1894986606 | 0;
        d = (d << 10 | d >>> 22) + a | 0;
        c += (a ^ (d | ~b)) + k[10] - 1051523 | 0;
        c = (c << 15 | c >>> 17) + d | 0;
        b += (d ^ (c | ~a)) + k[1] - 2054922799 | 0;
        b = (b << 21 | b >>> 11) + c | 0;
        a += (c ^ (b | ~d)) + k[8] + 1873313359 | 0;
        a = (a << 6 | a >>> 26) + b | 0;
        d += (b ^ (a | ~c)) + k[15] - 30611744 | 0;
        d = (d << 10 | d >>> 22) + a | 0;
        c += (a ^ (d | ~b)) + k[6] - 1560198380 | 0;
        c = (c << 15 | c >>> 17) + d | 0;
        b += (d ^ (c | ~a)) + k[13] + 1309151649 | 0;
        b = (b << 21 | b >>> 11) + c | 0;
        a += (c ^ (b | ~d)) + k[4] - 145523070 | 0;
        a = (a << 6 | a >>> 26) + b | 0;
        d += (b ^ (a | ~c)) + k[11] - 1120210379 | 0;
        d = (d << 10 | d >>> 22) + a | 0;
        c += (a ^ (d | ~b)) + k[2] + 718787259 | 0;
        c = (c << 15 | c >>> 17) + d | 0;
        b += (d ^ (c | ~a)) + k[9] - 343485551 | 0;
        b = (b << 21 | b >>> 11) + c | 0;
        x[0] = a + x[0] | 0;
        x[1] = b + x[1] | 0;
        x[2] = c + x[2] | 0;
        x[3] = d + x[3] | 0;
      }
      function md5blk(s) {
        var md5blks = [], i;
        for (i = 0; i < 64; i += 4) {
          md5blks[i >> 2] = s.charCodeAt(i) + (s.charCodeAt(i + 1) << 8) + (s.charCodeAt(i + 2) << 16) + (s.charCodeAt(i + 3) << 24);
        }
        return md5blks;
      }
      function md5blk_array(a) {
        var md5blks = [], i;
        for (i = 0; i < 64; i += 4) {
          md5blks[i >> 2] = a[i] + (a[i + 1] << 8) + (a[i + 2] << 16) + (a[i + 3] << 24);
        }
        return md5blks;
      }
      function md51(s) {
        var n = s.length, state = [1732584193, -271733879, -1732584194, 271733878], i, length, tail, tmp, lo, hi;
        for (i = 64; i <= n; i += 64) {
          md5cycle(state, md5blk(s.substring(i - 64, i)));
        }
        s = s.substring(i - 64);
        length = s.length;
        tail = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0];
        for (i = 0; i < length; i += 1) {
          tail[i >> 2] |= s.charCodeAt(i) << (i % 4 << 3);
        }
        tail[i >> 2] |= 128 << (i % 4 << 3);
        if (i > 55) {
          md5cycle(state, tail);
          for (i = 0; i < 16; i += 1) {
            tail[i] = 0;
          }
        }
        tmp = n * 8;
        tmp = tmp.toString(16).match(/(.*?)(.{0,8})$/);
        lo = parseInt(tmp[2], 16);
        hi = parseInt(tmp[1], 16) || 0;
        tail[14] = lo;
        tail[15] = hi;
        md5cycle(state, tail);
        return state;
      }
      function md51_array(a) {
        var n = a.length, state = [1732584193, -271733879, -1732584194, 271733878], i, length, tail, tmp, lo, hi;
        for (i = 64; i <= n; i += 64) {
          md5cycle(state, md5blk_array(a.subarray(i - 64, i)));
        }
        a = i - 64 < n ? a.subarray(i - 64) : new Uint8Array(0);
        length = a.length;
        tail = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0];
        for (i = 0; i < length; i += 1) {
          tail[i >> 2] |= a[i] << (i % 4 << 3);
        }
        tail[i >> 2] |= 128 << (i % 4 << 3);
        if (i > 55) {
          md5cycle(state, tail);
          for (i = 0; i < 16; i += 1) {
            tail[i] = 0;
          }
        }
        tmp = n * 8;
        tmp = tmp.toString(16).match(/(.*?)(.{0,8})$/);
        lo = parseInt(tmp[2], 16);
        hi = parseInt(tmp[1], 16) || 0;
        tail[14] = lo;
        tail[15] = hi;
        md5cycle(state, tail);
        return state;
      }
      function rhex(n) {
        var s = "", j;
        for (j = 0; j < 4; j += 1) {
          s += hex_chr[n >> j * 8 + 4 & 15] + hex_chr[n >> j * 8 & 15];
        }
        return s;
      }
      function hex2(x) {
        var i;
        for (i = 0; i < x.length; i += 1) {
          x[i] = rhex(x[i]);
        }
        return x.join("");
      }
      if (hex2(md51("hello")) !== "5d41402abc4b2a76b9719d911017c592") {
        add32 = function(x, y) {
          var lsw = (x & 65535) + (y & 65535), msw = (x >> 16) + (y >> 16) + (lsw >> 16);
          return msw << 16 | lsw & 65535;
        };
      }
      if (typeof ArrayBuffer !== "undefined" && !ArrayBuffer.prototype.slice) {
        (function() {
          function clamp(val, length) {
            val = val | 0 || 0;
            if (val < 0) {
              return Math.max(val + length, 0);
            }
            return Math.min(val, length);
          }
          ArrayBuffer.prototype.slice = function(from, to) {
            var length = this.byteLength, begin = clamp(from, length), end = length, num, target, targetArray, sourceArray;
            if (to !== undefined2) {
              end = clamp(to, length);
            }
            if (begin > end) {
              return new ArrayBuffer(0);
            }
            num = end - begin;
            target = new ArrayBuffer(num);
            targetArray = new Uint8Array(target);
            sourceArray = new Uint8Array(this, begin, num);
            targetArray.set(sourceArray);
            return target;
          };
        })();
      }
      function toUtf8(str) {
        if (/[\u0080-\uFFFF]/.test(str)) {
          str = unescape(encodeURIComponent(str));
        }
        return str;
      }
      function utf8Str2ArrayBuffer(str, returnUInt8Array) {
        var length = str.length, buff = new ArrayBuffer(length), arr = new Uint8Array(buff), i;
        for (i = 0; i < length; i += 1) {
          arr[i] = str.charCodeAt(i);
        }
        return returnUInt8Array ? arr : buff;
      }
      function arrayBuffer2Utf8Str(buff) {
        return String.fromCharCode.apply(null, new Uint8Array(buff));
      }
      function concatenateArrayBuffers(first, second, returnUInt8Array) {
        var result = new Uint8Array(first.byteLength + second.byteLength);
        result.set(new Uint8Array(first));
        result.set(new Uint8Array(second), first.byteLength);
        return returnUInt8Array ? result : result.buffer;
      }
      function hexToBinaryString(hex3) {
        var bytes = [], length = hex3.length, x;
        for (x = 0; x < length - 1; x += 2) {
          bytes.push(parseInt(hex3.substr(x, 2), 16));
        }
        return String.fromCharCode.apply(String, bytes);
      }
      function SparkMD52() {
        this.reset();
      }
      SparkMD52.prototype.append = function(str) {
        this.appendBinary(toUtf8(str));
        return this;
      };
      SparkMD52.prototype.appendBinary = function(contents) {
        this._buff += contents;
        this._length += contents.length;
        var length = this._buff.length, i;
        for (i = 64; i <= length; i += 64) {
          md5cycle(this._hash, md5blk(this._buff.substring(i - 64, i)));
        }
        this._buff = this._buff.substring(i - 64);
        return this;
      };
      SparkMD52.prototype.end = function(raw) {
        var buff = this._buff, length = buff.length, i, tail = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], ret;
        for (i = 0; i < length; i += 1) {
          tail[i >> 2] |= buff.charCodeAt(i) << (i % 4 << 3);
        }
        this._finish(tail, length);
        ret = hex2(this._hash);
        if (raw) {
          ret = hexToBinaryString(ret);
        }
        this.reset();
        return ret;
      };
      SparkMD52.prototype.reset = function() {
        this._buff = "";
        this._length = 0;
        this._hash = [1732584193, -271733879, -1732584194, 271733878];
        return this;
      };
      SparkMD52.prototype.getState = function() {
        return {
          buff: this._buff,
          length: this._length,
          hash: this._hash.slice()
        };
      };
      SparkMD52.prototype.setState = function(state) {
        this._buff = state.buff;
        this._length = state.length;
        this._hash = state.hash;
        return this;
      };
      SparkMD52.prototype.destroy = function() {
        delete this._hash;
        delete this._buff;
        delete this._length;
      };
      SparkMD52.prototype._finish = function(tail, length) {
        var i = length, tmp, lo, hi;
        tail[i >> 2] |= 128 << (i % 4 << 3);
        if (i > 55) {
          md5cycle(this._hash, tail);
          for (i = 0; i < 16; i += 1) {
            tail[i] = 0;
          }
        }
        tmp = this._length * 8;
        tmp = tmp.toString(16).match(/(.*?)(.{0,8})$/);
        lo = parseInt(tmp[2], 16);
        hi = parseInt(tmp[1], 16) || 0;
        tail[14] = lo;
        tail[15] = hi;
        md5cycle(this._hash, tail);
      };
      SparkMD52.hash = function(str, raw) {
        return SparkMD52.hashBinary(toUtf8(str), raw);
      };
      SparkMD52.hashBinary = function(content, raw) {
        var hash = md51(content), ret = hex2(hash);
        return raw ? hexToBinaryString(ret) : ret;
      };
      SparkMD52.ArrayBuffer = function() {
        this.reset();
      };
      SparkMD52.ArrayBuffer.prototype.append = function(arr) {
        var buff = concatenateArrayBuffers(this._buff.buffer, arr, true), length = buff.length, i;
        this._length += arr.byteLength;
        for (i = 64; i <= length; i += 64) {
          md5cycle(this._hash, md5blk_array(buff.subarray(i - 64, i)));
        }
        this._buff = i - 64 < length ? new Uint8Array(buff.buffer.slice(i - 64)) : new Uint8Array(0);
        return this;
      };
      SparkMD52.ArrayBuffer.prototype.end = function(raw) {
        var buff = this._buff, length = buff.length, tail = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], i, ret;
        for (i = 0; i < length; i += 1) {
          tail[i >> 2] |= buff[i] << (i % 4 << 3);
        }
        this._finish(tail, length);
        ret = hex2(this._hash);
        if (raw) {
          ret = hexToBinaryString(ret);
        }
        this.reset();
        return ret;
      };
      SparkMD52.ArrayBuffer.prototype.reset = function() {
        this._buff = new Uint8Array(0);
        this._length = 0;
        this._hash = [1732584193, -271733879, -1732584194, 271733878];
        return this;
      };
      SparkMD52.ArrayBuffer.prototype.getState = function() {
        var state = SparkMD52.prototype.getState.call(this);
        state.buff = arrayBuffer2Utf8Str(state.buff);
        return state;
      };
      SparkMD52.ArrayBuffer.prototype.setState = function(state) {
        state.buff = utf8Str2ArrayBuffer(state.buff, true);
        return SparkMD52.prototype.setState.call(this, state);
      };
      SparkMD52.ArrayBuffer.prototype.destroy = SparkMD52.prototype.destroy;
      SparkMD52.ArrayBuffer.prototype._finish = SparkMD52.prototype._finish;
      SparkMD52.ArrayBuffer.hash = function(arr, raw) {
        var hash = md51_array(new Uint8Array(arr)), ret = hex2(hash);
        return raw ? hexToBinaryString(ret) : ret;
      };
      return SparkMD52;
    });
  }
});

// release-lock.json
var release_lock_default = {
  board: "WAVESHARE_RLCD42",
  controller: "ST7305",
  chip: "esp32s3",
  flashBytes: 16777216,
  slotCapacity: 4194304,
  blankFlashMd5: "d5929b7a5ad99f511fc83d7d0b48b85f",
  version: "v0.1.0-alpha.3.1",
  commit: "268d18a59f61d2177fc5799d36ca3ad8ff026552",
  tagObject: "669f0c949950659a3de9766620e24807d54da899",
  label: "DRAFTOR_ALPHA_3_1_ON_MFIX1_CR2_JOINT_R2_WS_ROT180_TEST_ONLY",
  upgradeFrom: {
    version: "v0.1.0-alpha.3",
    commit: "f18939f8880e2278c231739d553fbf983c19e0f6",
    slot: 0,
    files: {
      "app.bin": {
        offset: 65536,
        bytes: 4021152,
        sha256: "165782a52c59f677579f92a0b35e950eed5f041df349813c37bff1e9ad5680bd",
        md5: "21695d723c88f0d43e84ae33f8eb848b"
      },
      "bootloader.bin": {
        offset: 0,
        bytes: 19968,
        sha256: "31b3c1be45dc5a76aa85c82540d6787b675e711eaf11021a5eea7e36f469c6de",
        md5: "51ea0a64aa9692776750b237b2a34821"
      },
      "partitions.bin": {
        offset: 32768,
        bytes: 3072,
        sha256: "a172a8ae4cd0db329d6de2635991e3f6e3feb374e0ee9dcab78d9d7b360df6c9",
        md5: "c0dc7c8326c9350832563a1aeb6abc13"
      },
      "boot_app0.bin": {
        offset: 57344,
        bytes: 8192,
        sha256: "f94c5d786a7a8fab06ac5d10e33bf37711a6697636dc037559ea19cc410a17f0",
        md5: "e6327541e2dc394ca2c3b3280ac0f39f"
      }
    }
  },
  files: {
    "app.bin": {
      offset: 65536,
      bytes: 4167920,
      sha256: "713db0211a04af75df5415e14749876eb6e2d374704d348775a11a5bb95958c3",
      md5: "ee4293320437c8b2368d83ae34688682"
    },
    "bootloader.bin": {
      offset: 0,
      bytes: 19968,
      sha256: "31b3c1be45dc5a76aa85c82540d6787b675e711eaf11021a5eea7e36f469c6de",
      md5: "51ea0a64aa9692776750b237b2a34821"
    },
    "partitions.bin": {
      offset: 32768,
      bytes: 3072,
      sha256: "a172a8ae4cd0db329d6de2635991e3f6e3feb374e0ee9dcab78d9d7b360df6c9",
      md5: "c0dc7c8326c9350832563a1aeb6abc13"
    },
    "boot_app0.bin": {
      offset: 57344,
      bytes: 8192,
      sha256: "f94c5d786a7a8fab06ac5d10e33bf37711a6697636dc037559ea19cc410a17f0",
      md5: "e6327541e2dc394ca2c3b3280ac0f39f"
    }
  },
  documents: {
    "FIRMWARE_MANIFEST.json": {
      bytes: 1440,
      sha256: "ee8be72f1af1206c3608939fa2ecd98909cb861b2b3b13a76c1ab7922f531a66"
    },
    "WAVESHARE_RLCD42.json": {
      bytes: 1440,
      sha256: "ee8be72f1af1206c3608939fa2ecd98909cb861b2b3b13a76c1ab7922f531a66"
    },
    "TF_RESOURCES.json": {
      bytes: 5747,
      sha256: "cbd05cec22120a827a1511e87a832c8500aa61d393da1c0cb8ffa992ae663083"
    },
    "RELEASE_PAIR.json": {
      bytes: 4976,
      sha256: "57c9d1cfad514b67211fcaddb6cf2478b99151996d18d7b4c8930d11fc56de71"
    },
    "BUILD_IDENTITY.json": {
      bytes: 3146,
      sha256: "65f088fae91d7d171ce374bcd8bea85cd7b84cdb2aed8f540e062d7eb6a88d01"
    },
    "MANIFEST.json": {
      bytes: 2618,
      sha256: "7bc1944536901c14ee72c1bbf108a26df28efd9c4cae9fdd1bf82ef793d89ef6"
    },
    SHA256SUMS: {
      bytes: 362,
      sha256: "2f0639a7f462acd6eaa3ea6382df76254313808c0684d503529508c70fb082e3"
    }
  },
  assets: [
    {
      name: "Draftor_v0.1.0-alpha.3.1_WAVESHARE_RLCD42_Firmware.zip",
      url: "https://github.com/Ohhellboy/Draftor/releases/download/v0.1.0-alpha.3.1/Draftor_v0.1.0-alpha.3.1_WAVESHARE_RLCD42_Firmware.zip",
      bytes: 3055386,
      sha256: "34e6098fffe3dd79a5aba34af3bb4cb24a70345a836af02cfdaf4dd7652fd6a6"
    },
    {
      name: "Draftor_v0.1.0-alpha.3.1_WAVESHARE_RLCD42_Source.zip",
      url: "https://github.com/Ohhellboy/Draftor/releases/download/v0.1.0-alpha.3.1/Draftor_v0.1.0-alpha.3.1_WAVESHARE_RLCD42_Source.zip",
      bytes: 8335906,
      sha256: "1654e9c74094ad0a6005b6096e02e63de8d0f817d2694af9789626af2dbeb06d"
    },
    {
      name: "Draftor_v0.1.0-alpha.3.1_WAVESHARE_RLCD42_MANIFEST.json",
      url: "https://github.com/Ohhellboy/Draftor/releases/download/v0.1.0-alpha.3.1/Draftor_v0.1.0-alpha.3.1_WAVESHARE_RLCD42_MANIFEST.json",
      bytes: 2618,
      sha256: "7bc1944536901c14ee72c1bbf108a26df28efd9c4cae9fdd1bf82ef793d89ef6"
    },
    {
      name: "SHA256SUMS",
      url: "https://github.com/Ohhellboy/Draftor/releases/download/v0.1.0-alpha.3.1/SHA256SUMS",
      bytes: 362,
      sha256: "2f0639a7f462acd6eaa3ea6382df76254313808c0684d503529508c70fb082e3"
    }
  ],
  runtime: [
    {
      name: "Draftor_v0.1.0-alpha.2.1_Resources.zip",
      url: "https://github.com/Ohhellboy/Draftor/releases/download/v0.1.0-alpha.2.1/Draftor_v0.1.0-alpha.2.1_Resources.zip",
      bytes: 60546074,
      sha256: "460096846036bd01c941bc07ab98e6db4e130a247563e44fa3cb01d12a9c6636"
    },
    {
      name: "Draftor_v0.1.0-alpha.3_WAVESHARE_RLCD42_LearningIndex.zip",
      url: "https://github.com/Ohhellboy/Draftor/releases/download/v0.1.0-alpha.3/Draftor_v0.1.0-alpha.3_WAVESHARE_RLCD42_LearningIndex.zip",
      bytes: 1831828,
      sha256: "05da4128d132c0673ae28bf9a1f35d3997a017cd1995d51d38051dc15f55c3eb"
    }
  ],
  directory: "firmware/alpha-3.1-713db0211a04/"
};

// src/pins.js
var PINS = release_lock_default;
var PRIOR = release_lock_default.upgradeFrom.files;

// src/diagnostics.js
var OPS = { 2: "FLASH_BEGIN", 3: "FLASH_DATA", 8: "SYNC", 9: "WRITE_REG", 10: "READ_REG", 11: "SPI_PARAMS", 13: "SPI_ATTACH", 14: "READ_FLASH_SLOW", 19: "MD5", 20: "SECURITY" };
var EVENTS = ["requestPortAttempts", "requestPortCancelled", "requestPortErrors", "openAttempts", "openSuccess", "openErrors", "closeAttempts", "closeSuccess", "closeErrors", "manualReconnects", "cancelRequests", "stubRequests", "resetRequests", "blockedWriteRequests"];
var CHECKS = ["chip", "flashBytes", "security", "originalIdentityMatch", "partitionRead", "partitionMd5Match", "otaRead", "otaMd5Match", "fullFlashMd5Match", "packageValidated", "savedPackageReimported", "originalState", "plan", "writeLock", "cleanup"];
var Diagnostics = class {
  #data;
  constructor({ build = "source-development", sourceCommit = "uncommitted", originType = "test", origin = "TEST", mode = "read-only", simulation = false } = {}) {
    this.#data = {
      schema: "draftor-diagnostics/1",
      schemaVersion: 1,
      build,
      sourceCommit,
      originType,
      origin,
      simulation,
      mode,
      stage: "IDLE",
      startedAt: (/* @__PURE__ */ new Date()).toISOString(),
      evidenceType: "PROGRAM_CONTROL_POINTS_NOT_INDEPENDENT_WIRE_CAPTURE",
      events: Object.fromEntries(EVENTS.map((k) => [k, 0])),
      commands: Object.fromEntries(Object.values(OPS).map((k) => [k, { attempted: 0, sent: 0, acceptedReplies: 0 }])),
      pendingCommands: 0,
      checks: Object.fromEntries(CHECKS.map((k) => [k, "NOT_RUN"])),
      firstError: null,
      lastError: null,
      closeResult: "NOT_RUN"
    };
  }
  event(name) {
    if (!EVENTS.includes(name)) throw Error("Unknown diagnostic event");
    this.#data.events[name]++;
  }
  stage(stage) {
    if (!/^[A-Z_]{2,64}$/.test(stage)) throw Error("Invalid stage");
    this.#data.stage = stage;
  }
  check(name, value) {
    if (!CHECKS.includes(name)) throw Error("Unknown diagnostic check");
    this.#data.checks[name] = structuredClone(value);
  }
  command(op, step) {
    const row = this.#data.commands[OPS[op]];
    if (!row || !["attempted", "sent", "acceptedReplies"].includes(step)) throw Error("Invalid counter");
    row[step]++;
  }
  pending(delta) {
    this.#data.pendingCommands += delta;
  }
  error(error) {
    const entry = { code: /^[A-Z_0-9]{1,48}$/.test(error?.code || "") ? error.code : "IO", stage: this.#data.stage };
    this.#data.firstError ??= entry;
    this.#data.lastError = entry;
  }
  closed(ok) {
    this.#data.closeResult = ok ? "CLOSED" : "FAILED_POSSIBLY_OPEN";
  }
  snapshot() {
    const d = this.#data;
    return structuredClone({ ...d, recordedAt: (/* @__PURE__ */ new Date()).toISOString(), nextStep: d.closeResult === "FAILED_POSSIBLY_OPEN" ? "SAVE_RECEIPT_CLOSE_TAB_CHECK_PORT_OWNER" : d.stage === "STOP" ? "PRESERVE_STATE_NO_AUTOMATIC_RETRY" : d.stage === "VERIFIED_BOOT_PENDING" ? "CLOSE_THEN_MANUAL_POWER_OFF_TF_AND_NORMAL_BOOT" : "FOLLOW_VISIBLE_READ_ONLY_OR_CONFIRMATION_STEP" });
  }
};
async function requestSerialPort(serial, diagnostics) {
  diagnostics.event("requestPortAttempts");
  try {
    return await serial.requestPort({ filters: [{ usbVendorId: 12346, usbProductId: 4097 }] });
  } catch (error) {
    diagnostics.event(error?.name === "NotFoundError" ? "requestPortCancelled" : "requestPortErrors");
    throw error;
  }
}

// src/safety.js
var import_spark_md5 = __toESM(require_spark_md5(), 1);
var Stop = class extends Error {
  constructor(code) {
    super(code);
    this.name = "Stop";
    this.code = code;
  }
};
function requireSafe(ok, code) {
  if (!ok) throw new Stop(code);
}
var hex = (n) => `0x${n.toString(16)}`;
var bytesEqual = (a, b) => a.length === b.length && a.every((v, i) => v === b[i]);
var u32 = (a, offset = 0) => new DataView(a.buffer, a.byteOffset, a.byteLength).getUint32(offset, true);
var le32 = (...values) => {
  const out = new Uint8Array(values.length * 4), view = new DataView(out.buffer);
  values.forEach((value, i) => view.setUint32(i * 4, value, true));
  return out;
};
function concat(...arrays) {
  const out = new Uint8Array(arrays.reduce((n, a) => n + a.length, 0));
  let at = 0;
  for (const a of arrays) {
    out.set(a, at);
    at += a.length;
  }
  return out;
}
async function sha256(bytes) {
  const digest = await crypto.subtle.digest("SHA-256", bytes);
  return Array.from(new Uint8Array(digest), (n) => n.toString(16).padStart(2, "0")).join("");
}
var md5 = (bytes) => import_spark_md5.default.ArrayBuffer.hash(bytes.slice().buffer);
function deepFreeze(object) {
  for (const value of Object.values(object)) if (value && typeof value === "object") deepFreeze(value);
  return Object.freeze(object);
}
function normalizeMac(value) {
  const out = String(value ?? "").toLowerCase().replace(/[:-]/g, "");
  requireSafe(/^[0-9a-f]{12}$/.test(out) && out !== "000000000000" && out !== "ffffffffffff", "IDENTITY");
  return out;
}
function otaCrc(data) {
  let crc = 0;
  for (const value of data) {
    crc ^= value;
    for (let bit = 0; bit < 8; bit++) crc = crc >>> 1 ^ (crc & 1 ? 3988292384 : 0);
  }
  return (crc ^ 4294967295) >>> 0;
}
var PARTITIONS = deepFreeze([
  ["nvs", 1, 2, 36864, 20480],
  ["otadata", 1, 0, 57344, 8192],
  ["app0", 0, 16, 65536, 4194304],
  ["app1", 0, 17, 4259840, 4194304],
  ["ime_ro", 64, 0, 8454144, 2097152],
  ["ffat", 1, 129, 10551296, 6160384],
  ["coredump", 1, 3, 16711680, 65536]
]);
function checkPartitions(data) {
  requireSafe([3072, 4096].includes(data.length), "PARTITIONS");
  const rows = [];
  for (let at = 0; at < 3072; at += 32) {
    const magic = data[at] | data[at + 1] << 8;
    if (magic === 65535 || magic === 60395) break;
    requireSafe(magic === 20650 && u32(data, at + 28) === 0, "PARTITIONS");
    const name = new TextDecoder("ascii").decode(data.slice(at + 12, at + 28)).split("\0")[0];
    rows.push([name, data[at + 2], data[at + 3], u32(data, at + 4), u32(data, at + 8)]);
  }
  requireSafe(JSON.stringify(rows) === JSON.stringify(PARTITIONS), "PARTITIONS");
  return rows;
}
function activeSlot(data) {
  requireSafe(data.length === 8192, "OTA");
  const entries = [];
  for (const at of [0, 4096]) {
    const entry = data.slice(at, at + 32);
    if (entry.every((x) => x === 255) || entry.slice(0, 4).every((x) => x === 0) && entry.slice(4).every((x) => x === 255)) continue;
    const seq = u32(entry), state = u32(entry, 24);
    requireSafe(seq > 0 && seq < 4294967295 && [2, 4294967295].includes(state) && u32(entry, 28) === otaCrc(entry.slice(0, 4)), "OTA");
    entries.push(seq);
  }
  requireSafe(entries.length === 1, "OTA");
  return (entries[0] - 1) % 2;
}

// src/firmware.js
deepFreeze(PINS);
var verified = /* @__PURE__ */ new WeakMap();
var releaseIsVerified = (release) => verified.has(release);
function releaseFile(release, name) {
  requireSafe(verified.has(release) && PINS.files[name], "ASSET");
  return verified.get(release)[name].slice();
}
async function verifyRelease(inputs) {
  const files = {};
  for (const [name, pin] of Object.entries({ ...PINS.documents, ...PINS.files })) {
    const bytes = inputs[name];
    requireSafe(bytes instanceof Uint8Array && bytes.length === pin.bytes, "ASSET");
    const copy = bytes.slice();
    requireSafe(await sha256(copy) === pin.sha256, "ASSET");
    if (PINS.files[name]) {
      requireSafe(md5(copy) === pin.md5, "ASSET");
      files[name] = copy;
    }
  }
  const manifest = JSON.parse(new TextDecoder().decode(inputs["FIRMWARE_MANIFEST.json"]));
  const pair = JSON.parse(new TextDecoder().decode(inputs["RELEASE_PAIR.json"]));
  requireSafe(manifest.version === PINS.version && manifest.board === PINS.board && manifest.chip === PINS.chip && manifest.flash_bytes === PINS.flashBytes, "ASSET");
  const releaseRecord = JSON.parse(new TextDecoder().decode(inputs["MANIFEST.json"]));
  requireSafe(pair.version === PINS.version && pair.app.sha256 === PINS.files["app.bin"].sha256 && releaseRecord.tag === PINS.version && releaseRecord.release_commit === PINS.commit && releaseRecord.tag_object === PINS.tagObject && releaseRecord.app.sha256 === pair.app.sha256, "ASSET");
  for (const name of Object.keys(PINS.files)) {
    const pin = PINS.files[name], item = manifest.files[name];
    requireSafe(item.bytes === pin.bytes && item.offset === pin.offset && item.sha256 === pin.sha256, "ASSET");
  }
  for (const name of ["app.bin", "bootloader.bin"]) {
    const b = files[name];
    requireSafe(b.length >= 24 && b[0] === 233 && (b[12] | b[13] << 8) === 9, "IMAGE");
  }
  requireSafe(files["app.bin"].length > 0 && files["app.bin"].length <= PINS.slotCapacity && files["bootloader.bin"].length < 32768, "CAPACITY");
  requireSafe(new TextDecoder().decode(files["app.bin"]).includes(PINS.label), "IMAGE");
  checkPartitions(files["partitions.bin"]);
  requireSafe(activeSlot(files["boot_app0.bin"]) === 0, "OTA");
  const release = Object.freeze({ version: PINS.version, board: PINS.board, appSha256: PINS.files["app.bin"].sha256 });
  verified.set(release, files);
  return release;
}
var DOWNLOAD_IDLE_MS = 6e4;
var DownloadFailure = class extends Stop {
  constructor(category, detail = {}) {
    super(["LENGTH", "SHA256", "MD5", "RELEASE"].includes(category) ? "ASSET" : category === "CANCELLED" ? "CANCELLED" : "DOWNLOAD");
    this.name = "DownloadFailure";
    this.detail = Object.freeze({ category, ...detail });
  }
};
function abortable(work, signal) {
  if (signal.aborted) return Promise.reject(new Error("download aborted"));
  return new Promise((resolve, reject) => {
    const abort = () => {
      signal.removeEventListener("abort", abort);
      reject(new Error("download aborted"));
    };
    signal.addEventListener("abort", abort, { once: true });
    Promise.resolve(work).then((value) => {
      signal.removeEventListener("abort", abort);
      resolve(value);
    }, (error) => {
      signal.removeEventListener("abort", abort);
      reject(error);
    });
  });
}
async function readPinnedAsset({ entry, controller, fetcher, idleTimeoutMs, onProgress }) {
  const { name, pin, url } = entry, signal = controller.signal, limit = pin.bytes ?? pin.maxBytes;
  let reader, response, buffer, received = 0, expected = pin.bytes, httpStatus = null, stage = "CONNECTING", timer, complete = false;
  const detail = () => ({ file: name, stage, httpStatus, receivedBytes: received, expectedBytes: expected });
  const failure = (category) => new DownloadFailure(category, detail());
  const emit = () => onProgress(detail());
  const arm = () => {
    clearTimeout(timer);
    timer = setTimeout(() => controller.abort("IDLE_TIMEOUT"), idleTimeoutMs);
  };
  const alive = () => {
    if (signal.aborted) throw failure(signal.reason === "IDLE_TIMEOUT" ? "IDLE_TIMEOUT" : "CANCELLED");
  };
  emit();
  arm();
  try {
    alive();
    response = await abortable(fetcher.call(globalThis, url, { redirect: "error", credentials: "omit", cache: "no-store", signal }), signal);
    alive();
    httpStatus = response.status;
    if (!response.ok || response.redirected) throw failure("HTTP_STATUS");
    if (!response.body) throw failure("INCOMPLETE");
    const encoding = response.headers.get("content-encoding"), length = response.headers.get("content-length");
    if ((!encoding || encoding === "identity") && length !== null) {
      const n = Number(length);
      if (!Number.isSafeInteger(n) || n < 0 || n > limit || pin.bytes !== void 0 && n !== pin.bytes) throw failure("LENGTH");
      expected = n;
    }
    reader = response.body.getReader();
    buffer = new Uint8Array(limit);
    stage = "RECEIVING";
    emit();
    while (true) {
      alive();
      const { value, done } = await abortable(reader.read(), signal);
      alive();
      if (done) break;
      if (!(value instanceof Uint8Array)) throw failure("INCOMPLETE");
      if (!value.byteLength) continue;
      if (received + value.byteLength > limit || expected !== void 0 && received + value.byteLength > expected) throw failure("LENGTH");
      buffer.set(value, received);
      received += value.byteLength;
      arm();
      emit();
    }
    clearTimeout(timer);
    if (!received || expected !== void 0 && received !== expected) throw failure("INCOMPLETE");
    stage = "VERIFYING";
    emit();
    const bytes = buffer.subarray(0, received);
    if (await sha256(bytes) !== pin.sha256) throw failure("SHA256");
    alive();
    if (pin.md5 && md5(bytes) !== pin.md5) throw failure("MD5");
    alive();
    const result = received === buffer.length ? buffer : bytes.slice();
    if (result !== buffer) buffer.fill(0);
    complete = true;
    return result;
  } catch (error) {
    throw signal.aborted ? failure(signal.reason === "IDLE_TIMEOUT" ? "IDLE_TIMEOUT" : "CANCELLED") : error instanceof DownloadFailure ? error : failure("NETWORK");
  } finally {
    clearTimeout(timer);
    if (!complete) {
      buffer?.fill(0);
      controller.abort(signal.reason || "FAILED");
      try {
        Promise.resolve(reader ? reader.cancel() : response?.body?.cancel()).catch(() => {
        });
      } catch {
      }
    }
    try {
      reader?.releaseLock();
    } catch {
    }
  }
}
var ReleaseDownloader = class {
  #base;
  #fetch;
  #idle;
  #notify;
  #entries;
  #cache = /* @__PURE__ */ new Map();
  #active;
  #attempt = 0;
  #history = [];
  #current = { stage: "IDLE" };
  #disposed = false;
  constructor({ base = new URL("../firmware/", import.meta.url), fetcher = fetch, idleTimeoutMs = DOWNLOAD_IDLE_MS, onProgress = () => {
  }, extras = [] } = {}) {
    requireSafe(Number.isFinite(idleTimeoutMs) && idleTimeoutMs > 0, "DOWNLOAD_CONFIG");
    this.#base = new URL(base);
    this.#fetch = fetcher;
    this.#idle = idleTimeoutMs;
    this.#notify = onProgress;
    this.#entries = Object.entries({ ...PINS.documents, ...PINS.files }).map(([name, pin]) => ({ name, pin, url: new URL(name, this.#base) }));
    for (const extra of extras) {
      requireSafe(/^[A-Za-z0-9_.-]+$/.test(extra.name) && !this.#entries.some((e) => e.name === extra.name), "DOWNLOAD_CONFIG");
      requireSafe(Number.isSafeInteger(extra.pin.bytes) && extra.pin.bytes > 0 && extra.pin.bytes <= PINS.flashBytes && /^[a-f0-9]{64}$/.test(extra.pin.sha256), "DOWNLOAD_CONFIG");
      this.#entries.push({ name: extra.name, pin: Object.freeze({ ...extra.pin }), url: new URL(extra.url, this.#base) });
    }
    for (const entry of this.#entries) requireSafe(entry.url.origin === this.#base.origin, "ASSET");
  }
  snapshot() {
    return structuredClone({
      schema: "draftor-download/1",
      attempt: this.#attempt,
      idleTimeoutMs: this.#idle,
      totalDeadlineMs: null,
      ...this.#current,
      verifiedFiles: [...this.#cache.keys()],
      history: this.#history
    });
  }
  #emit(value) {
    this.#current = { ...value, attempt: this.#attempt, verifiedCount: this.#cache.size, fileCount: this.#entries.length };
    this.#notify(this.snapshot());
  }
  #remember(value) {
    this.#history.push(value);
    if (this.#history.length > 64) this.#history.shift();
  }
  cancel() {
    this.#active?.abort("CANCELLED");
  }
  dispose() {
    this.#disposed = true;
    this.cancel();
    for (const b of this.#cache.values()) b.fill(0);
    this.#cache.clear();
  }
  extraFile(name) {
    requireSafe(this.#cache.has(name) && !PINS.files[name] && !PINS.documents[name], "ASSET");
    return this.#cache.get(name).slice();
  }
  async #read(entry, controller, index) {
    const started = performance.now();
    try {
      const bytes = await readPinnedAsset({
        entry,
        controller,
        fetcher: this.#fetch,
        idleTimeoutMs: this.#idle,
        onProgress: (value) => this.#emit({ ...value, fileIndex: index + 1 })
      });
      this.#cache.set(entry.name, bytes);
      const detail = { file: entry.name, stage: "VERIFIED", receivedBytes: bytes.length, expectedBytes: entry.pin.bytes };
      this.#emit({ ...detail, fileIndex: index + 1 });
      this.#remember({ attempt: this.#attempt, ...detail, elapsedMs: Math.round(performance.now() - started), result: "VERIFIED" });
    } catch (e) {
      this.#remember({ attempt: this.#attempt, ...e.detail, elapsedMs: Math.round(performance.now() - started), result: "FAILED" });
      throw e;
    }
  }
  async load({ signal } = {}) {
    requireSafe(!this.#active && !this.#disposed, "DOWNLOAD_STATE");
    const controller = new AbortController();
    this.#active = controller;
    this.#attempt++;
    const abort = () => controller.abort("CANCELLED");
    signal?.addEventListener("abort", abort, { once: true });
    if (signal?.aborted) abort();
    try {
      for (let index = 0; index < this.#entries.length; index++) {
        if (controller.signal.aborted) throw new DownloadFailure("CANCELLED", { file: this.#entries[index].name, stage: "CONNECTING", httpStatus: null });
        const entry = this.#entries[index];
        if (this.#cache.has(entry.name)) {
          this.#emit({ file: entry.name, stage: "REUSED", fileIndex: index + 1, receivedBytes: entry.pin.bytes, expectedBytes: entry.pin.bytes });
          this.#remember({ attempt: this.#attempt, file: entry.name, stage: "REUSED", result: "VERIFIED_CACHE" });
        } else await this.#read(entry, controller, index);
      }
      this.#emit({ stage: "VERIFYING_RELEASE" });
      let release;
      try {
        release = await verifyRelease(Object.fromEntries(this.#cache));
      } catch {
        if (controller.signal.aborted) throw new DownloadFailure("CANCELLED", { file: null, stage: "VERIFYING_RELEASE", httpStatus: null });
        for (const b of this.#cache.values()) b.fill(0);
        this.#cache.clear();
        throw new DownloadFailure("RELEASE", { file: null, stage: "VERIFYING_RELEASE", httpStatus: null });
      }
      if (controller.signal.aborted) throw new DownloadFailure("CANCELLED", { file: null, stage: "VERIFYING_RELEASE", httpStatus: null });
      this.#emit({ stage: "READY" });
      return release;
    } catch (error) {
      const e = error instanceof DownloadFailure ? error : new DownloadFailure("NETWORK", { file: null, stage: this.#current.stage, httpStatus: null });
      this.#emit({ stage: e.detail.category === "CANCELLED" ? "CANCELLED" : "FAILED", error: e.detail });
      throw e;
    } finally {
      signal?.removeEventListener("abort", abort);
      this.#active = void 0;
    }
  }
};
function tableMatchesRelease(release, actual) {
  checkPartitions(actual);
  requireSafe(bytesEqual(actual.slice(0, 3072), releaseFile(release, "partitions.bin")), "PARTITIONS");
}

// src/factory-pins.js
var FACTORY = deepFreeze({
  "commit": "d0644cf2c7a89459538935404ee04b76648e7dec",
  "bytes": 4548144,
  "sha256": "d0591315a722d33f4a08931a0341ab840a6c15c56b289d621e8fc18bec8d55a8",
  "md5": "4c88298de096e1cdf01a1433dd6896cd",
  "git_blob_sha1": "de836216f297a8f3c25b82a4e944682bbf90cca5",
  "offset": 0,
  "partitions": [
    {
      "type": 1,
      "subtype": 2,
      "offset": "0x9000",
      "size": "0x6000",
      "label": "nvs",
      "flags": 0
    },
    {
      "type": 1,
      "subtype": 1,
      "offset": "0xf000",
      "size": "0x1000",
      "label": "phy_init",
      "flags": 0
    },
    {
      "type": 0,
      "subtype": 0,
      "offset": "0x10000",
      "size": "0x800000",
      "label": "factory",
      "flags": 0
    }
  ],
  "header": "e903024f4c893c40ee000000090000000063000000000001",
  "repository": "https://github.com/waveshareteam/ESP32-S3-RLCD-4.2",
  "file": "firmware/ESP32-S3-RLCD-4.2_FactoryOnly_20260120.bin",
  "tableSha256": "597f3a1bd0e54c833cea76f49728719f67a09d69995046f077727904d0267ef4",
  "fingerprint": [
    {
      "offset": 0,
      "bytes": 36864,
      "md5": "e901c055ab7598f98b053ba3d50dbd00"
    },
    {
      "offset": 65536,
      "bytes": 4482608,
      "md5": "43632d06e0a705969cbcd7bb3eb1da0b"
    },
    {
      "offset": 4548144,
      "bytes": 12229072,
      "md5": "db8a00c2dc71ca9943c0a9b074238206"
    }
  ],
  "mutableRanges": [
    {
      "offset": 36864,
      "bytes": 28672,
      "reason": "factory NVS and phy_init; may change on ordinary factory boot, erased only after separate approval"
    }
  ],
  "draftorInitializedFullMd5": "4e805a469b67740ccaad7e3807ba0509"
});

// src/first-install.js
var FIRST_FILES = Object.freeze(["bootloader.bin", "partitions.bin", "boot_app0.bin", "app.bin"]);
var CLEAN_INITIAL_STATES = Object.freeze(["blank", "waveshare-factory-20260120", "unrecognized"]);
function cleanStateAllowed(state) {
  return CLEAN_INITIAL_STATES.includes(state);
}
async function inspectOriginalFlash(driver, table, ota) {
  if (await driver.flashMd5(0, PINS.flashBytes) === PINS.blankFlashMd5)
    return { firmware: "blank", activeApp: "none" };
  if (await isFactoryTable(table)) {
    let matches = true;
    for (const row of FACTORY.fingerprint) {
      if (await driver.flashMd5(row.offset, row.bytes) !== row.md5) matches = false;
    }
    if (matches) return { firmware: "waveshare-factory-20260120", activeApp: "factory" };
  }
  if (await sha256(table.subarray(0, 3072)) === PRIOR["partitions.bin"].sha256) {
    const slot = activeSlot(ota);
    const at = slot === 0 ? 65536 : 4259840;
    const current = PINS.files["app.bin"];
    requireSafe(await driver.flashMd5(at, current.bytes) !== current.md5, "ALREADY_CURRENT");
    requireSafe(slot === 0, "UNQUALIFIED_SLOT");
    await requireAlpha3(driver);
    return { firmware: "draftor-alpha3-app0", activeApp: "app0" };
  }
  return { firmware: "unrecognized", activeApp: "unknown" };
}
async function isFactoryTable(table) {
  return table.length === 4096 && await sha256(table) === FACTORY.tableSha256;
}
async function verifyInitialFlash(driver, source) {
  requireSafe(["blank", "waveshare-factory-20260120"].includes(source), "UNKNOWN");
  if (source === "blank") {
    requireSafe(await driver.flashMd5(0, PINS.flashBytes) === PINS.blankFlashMd5, "UNKNOWN");
  } else {
    for (const row of FACTORY.fingerprint)
      requireSafe(await driver.flashMd5(row.offset, row.bytes) === row.md5, "FACTORY_FINGERPRINT");
  }
}
async function requireAlpha3(driver) {
  for (const name of ["bootloader.bin", "app.bin"]) {
    const pin = PRIOR[name];
    requireSafe(await driver.flashMd5(pin.offset, pin.bytes) === pin.md5, "UNQUALIFIED_FIRMWARE");
  }
}

// src/recovery-zip.js
var PACKAGE_NAMES = Object.freeze(["manifest.json", "flash.bin", "README.zh-CN.txt", "README.en.txt"]);
var MAX_PACKAGE_BYTES = 16777216 + 32768;
var te = new TextEncoder();
var td = new TextDecoder("utf-8", { fatal: true });
var crcTable = Uint32Array.from({ length: 256 }, (_, n) => {
  for (let i = 0; i < 8; i++) n = n >>> 1 ^ (n & 1 ? 3988292384 : 0);
  return n >>> 0;
});

// src/recovery-package.js
var te2 = new TextEncoder();
var td2 = new TextDecoder("utf-8", { fatal: true });
var validated = /* @__PURE__ */ new WeakMap();
function checkedIdentity(info) {
  requireSafe(info?.chip === "ESP32-S3" && info.flashBytes === PINS.flashBytes, "CHIP");
  requireSafe(info.securityKnown === true && info.secureBoot === false && info.flashEncryption === false && info.securityRule === "ESP32S3_ROM20_ESPt531_V1" && info.romChipId === 9, "SECURITY");
  const flags = info.securityFlags, count = info.cryptCount;
  requireSafe(Number.isInteger(flags) && flags >= 0 && (flags & ~2047) === 0 && (flags & 5) === 0 && Number.isInteger(count) && count >= 0 && count <= 7 && count.toString(2).split("1").length % 2 === 1, "SECURITY");
  return { chip: info.chip, flashBytes: info.flashBytes, mac: normalizeMac(info.mac), security: { rule: info.securityRule, flags, cryptCount: count, romChipId: 9, secureBoot: false, flashEncryption: false } };
}
function sameOriginalIdentity(info, original) {
  const actual = checkedIdentity(info);
  requireSafe(actual.mac === original.mac, "IDENTITY");
  requireSafe(JSON.stringify(actual) === JSON.stringify(original), "SECURITY_CHANGED");
  return actual;
}
function recoverySnapshot(handle) {
  const p = validated.get(handle);
  requireSafe(p, "PACKAGE_REQUIRED");
  return { manifest: structuredClone(p.manifest), image: p.image.slice() };
}
function recoverySummary(handle) {
  const p = validated.get(handle);
  requireSafe(p, "PACKAGE_REQUIRED");
  return { createdAt: p.manifest.createdAt, firmware: p.manifest.original.firmware, bytes: PINS.flashBytes, activeApp: p.manifest.original.activeApp };
}

// src/install-protection.js
var APP_END = 65536 + Math.ceil(PINS.files["app.bin"].bytes / 4096) * 4096;
var PRIVATE_RANGES = [[0, 65536], [APP_END, PINS.flashBytes - APP_END]];
var te3 = new TextEncoder();
var td3 = new TextDecoder("utf-8", { fatal: true });
var live = /* @__PURE__ */ new WeakMap();
function savedProtection(handle, { mode, mac } = {}) {
  const x = live.get(handle);
  requireSafe(x?.saved, "PROTECTION_SAVE");
  requireSafe(x.point.mode === mode && x.point.device.mac === mac, "PROTECTION_SCOPE");
  return structuredClone(x.point);
}

// src/session.js
var UPDATE_NEVER = ["bootloader", "partition table", "otadata", "NVS / pairing", "inactive App", "ime_ro", "ffat", "coredump", "TF card"];
var InstallSession = class {
  #driver;
  #release;
  #plan;
  #fingerprint;
  #mac;
  #busy = false;
  #writesEnabled;
  #state = "IDLE";
  #receipt;
  #emit;
  #cancelled = false;
  #freshEnabled;
  #bindSelectedIdentity;
  #route;
  #candidate;
  #backupMd5;
  #capturedSha256;
  #diagnostics;
  #productProtection;
  #allowCleanInstall;
  #initialMd5;
  #automaticInstall;
  constructor(driver, release, { route, hardwareWritesEnabled = false, hardwareFreshWritesEnabled = false, bindSelectedIdentity = false, candidate = false, productProtection = false, allowCleanInstall = false, automaticInstall = false, diagnostics, onState = () => {
  } } = {}) {
    this.#diagnostics = diagnostics;
    requireSafe(automaticInstall && ["fresh", "update"].includes(route), "BUILD_SCOPE");
    this.#route = route;
    requireSafe(!(hardwareWritesEnabled && hardwareFreshWritesEnabled), "BUILD_SCOPE");
    requireSafe(!(candidate && (hardwareWritesEnabled || hardwareFreshWritesEnabled)), "BUILD_SCOPE");
    requireSafe(!productProtection || candidate && bindSelectedIdentity, "BUILD_SCOPE");
    this.#productProtection = productProtection;
    requireSafe(!allowCleanInstall || candidate && !productProtection, "BUILD_SCOPE");
    this.#allowCleanInstall = allowCleanInstall;
    requireSafe(!automaticInstall || candidate && allowCleanInstall && bindSelectedIdentity && !productProtection, "BUILD_SCOPE");
    this.#automaticInstall = automaticInstall;
    this.#candidate = candidate;
    this.#freshEnabled = hardwareFreshWritesEnabled;
    this.#bindSelectedIdentity = bindSelectedIdentity;
    this.#driver = driver;
    this.#release = release;
    this.#writesEnabled = hardwareWritesEnabled;
    this.#emit = onState;
    this.#receipt = {
      status: "IDLE",
      simulation: driver.kind === "simulation",
      release: PINS.version,
      appSha256: PINS.files["app.bin"].sha256,
      eraseStarted: false,
      writeStarted: false,
      independentVerification: false,
      resetIssued: false,
      deviceQualification: "DEVICE_PENDING",
      tfResources: "NOT_CHECKED"
    };
  }
  get state() {
    return this.#state;
  }
  get plan() {
    return this.#plan;
  }
  get selectedIdentity() {
    return this.#mac;
  }
  // Display only, never included in receipts.
  get backupVerified() {
    return this.#backupMd5 !== void 0;
  }
  receipt() {
    return structuredClone({ ...this.#receipt, mutationStarted: this.#driver.flashMutationStarted ?? (this.#receipt.eraseStarted || this.#receipt.writeStarted), ...this.#diagnostics ? { diagnostics: this.#diagnostics.snapshot() } : {} });
  }
  #set(status) {
    this.#state = status;
    this.#receipt.status = status;
    this.#diagnostics?.stage(status);
    this.#emit(status, this.receipt());
  }
  #alive() {
    requireSafe(!this.#cancelled, "CANCELLED");
  }
  async #run(fn) {
    requireSafe(!this.#busy, "BUSY");
    this.#busy = true;
    try {
      this.#alive();
      return await fn();
    } catch (error) {
      const code = this.#cancelled ? this.#receipt.error || "CANCELLED" : error instanceof Stop ? error.code : "IO";
      this.#receipt.error = code;
      this.#diagnostics?.error(new Stop(code));
      if (this.receipt().mutationStarted) this.#receipt.flashOutcome = "POSSIBLY_PARTIAL";
      this.#set("STOP");
      throw new Stop(code);
    } finally {
      this.#busy = false;
    }
  }
  async #identity() {
    this.#alive();
    const info = await this.#driver.identity();
    requireSafe(info.chip === "ESP32-S3", "CHIP");
    requireSafe(info.flashBytes === PINS.flashBytes, "FLASH");
    requireSafe(info.securityKnown === true && info.secureBoot === false && info.flashEncryption === false, "SECURITY");
    const actual = normalizeMac(info.mac);
    if (this.#mac === void 0 && this.#bindSelectedIdentity) this.#mac = actual;
    requireSafe(actual === this.#mac, "IDENTITY");
    this.#diagnostics?.check("originalIdentityMatch", true);
    return info;
  }
  async #metadata() {
    this.#alive();
    const table = await this.#driver.readFlash(32768, 4096);
    this.#diagnostics?.check("partitionRead", true);
    this.#alive();
    const ota = await this.#driver.readFlash(57344, 8192);
    this.#diagnostics?.check("otaRead", true);
    requireSafe(table.length === 4096 && ota.length === 8192, "READBACK");
    const tableMatch = await this.#driver.flashMd5(32768, 4096) === md5(table);
    this.#diagnostics?.check("partitionMd5Match", tableMatch);
    requireSafe(tableMatch, "READBACK");
    const otaMatch = await this.#driver.flashMd5(57344, 8192) === md5(ota);
    this.#diagnostics?.check("otaMd5Match", otaMatch);
    requireSafe(otaMatch, "READBACK");
    this.#alive();
    return { table, ota, fingerprint: `${await sha256(table)}:${await sha256(ota)}` };
  }
  async prepare({ boardConfirmed, expectedMac }) {
    return this.#run(async () => {
      requireSafe(this.#state === "IDLE", "STATE");
      requireSafe(releaseIsVerified(this.#release), "ASSET");
      requireSafe(this.#automaticInstall || boardConfirmed === true, "BOARD");
      this.#mac = this.#bindSelectedIdentity ? void 0 : normalizeMac(expectedMac);
      this.#set("CONNECTING");
      await this.#driver.connect();
      this.#set("CHECKING");
      await this.#identity();
      const { table, ota, fingerprint } = await this.#metadata();
      let mode = "update", slot, initialState = "compatible-draftor";
      if (this.#allowCleanInstall) {
        const original = await inspectOriginalFlash(this.#driver, table, ota);
        this.#initialMd5 = await this.#driver.flashMd5(0, PINS.flashBytes);
        if (this.#route === "update") {
          requireSafe(original.firmware === "draftor-alpha3-app0", "UNQUALIFIED_FIRMWARE");
          tableMatchesRelease(this.#release, table);
          slot = activeSlot(ota);
        } else {
          requireSafe(this.#route === "fresh" && original.firmware !== "draftor-alpha3-app0", "USE_UPGRADE");
          mode = "fresh";
          slot = 0;
          initialState = original.firmware;
          if (initialState === "blank") this.#backupMd5 = PINS.blankFlashMd5;
        }
      } else if (table.every((v) => v === 255) && ota.every((v) => v === 255)) {
        requireSafe(await this.#driver.flashMd5(0, PINS.flashBytes) === PINS.blankFlashMd5, "UNKNOWN");
        mode = "fresh";
        slot = 0;
        initialState = "blank";
      } else if (await isFactoryTable(table)) {
        initialState = "waveshare-factory-20260120";
        await verifyInitialFlash(this.#driver, initialState);
        mode = "fresh";
        slot = 0;
      } else {
        tableMatchesRelease(this.#release, table);
        slot = activeSlot(ota);
      }
      if (this.#candidate && mode === "update") {
        requireSafe(slot === 0, "UNQUALIFIED_SLOT");
        await requireAlpha3(this.#driver);
      }
      requireSafe(mode === this.#route, "BUILD_SCOPE");
      const offset = slot === 0 ? 65536 : 4259840;
      let targetMd5;
      if (mode === "fresh") {
        const initialized = new Uint8Array(PINS.flashBytes).fill(255);
        for (const name of FIRST_FILES) initialized.set(releaseFile(this.#release, name), PINS.files[name].offset);
        targetMd5 = md5(initialized);
        initialized.fill(0);
      }
      const writes = mode === "update" ? [{ name: "app.bin", offset, bytes: PINS.files["app.bin"].bytes }] : FIRST_FILES.map((name) => ({ name, offset: PINS.files[name].offset, bytes: PINS.files[name].bytes }));
      this.#fingerprint = fingerprint;
      this.#plan = deepFreeze({
        mode,
        initialState,
        appSlot: `app${slot}`,
        appOffset: hex(offset),
        appBytes: PINS.files["app.bin"].bytes,
        appSha256: PINS.files["app.bin"].sha256,
        writes: writes.map((w) => ({ ...w, offsetHex: hex(w.offset), endExclusive: hex(w.offset + w.bytes), sectorEndExclusive: hex(w.offset + Math.ceil(w.bytes / 4096) * 4096) })),
        fullErase: mode === "fresh",
        atomicUpdate: false,
        interruption: this.#productProtection ? "Flash may be partial; stop without retry, alternate slot or reboot. Use saved installation protection to prepare exact original recovery, or an independent full backup." : "Active App may be partial; no automatic retry, alternate slot or reboot. Recover from verified private backups.",
        neverWrite: mode === "update" ? UPDATE_NEVER : ["TF card"],
        backupPolicy: this.#allowCleanInstall && initialState === "blank" ? "PROVEN_BLANK_NO_BACKUP_REQUIRED" : "SAVED_ORIGINAL_REQUIRED",
        requires: this.#productProtection ? ["physical Waveshare ST7305", "exact supported original state and same ROM identity", "installation protection file saved and actual bytes read back", "TF removed", mode === "fresh" ? "explicit full internal Flash erase approval" : "explicit App-only reinstall approval"] : mode === "update" ? ["physical Waveshare board", this.#bindSelectedIdentity ? "same selected USB identity bound to this session" : "matching private MAC", "verified recoverable Flash and TF backups", "TF removed", "explicit plan approval"] : [this.#allowCleanInstall ? "supported hardware and current original full image" : "proven blank or exact pinned factory fingerprint", this.#allowCleanInstall && initialState === "blank" ? "complete ROM blank proof; no original contents to back up" : "verified recoverable full Flash backup", "explicit full internal Flash erase approval", "TF removed", "ordinary boot qualification pending"],
        ...mode === "fresh" ? {
          eraseRange: { offset: 0, bytes: PINS.flashBytes },
          eraseMethod: "ROM FLASH_BEGIN then complete all-FF MD5",
          factoryCommit: initialState === "waveshare-factory-20260120" ? FACTORY.commit : null,
          clears: ["entire internal Flash", "old firmware", "settings", "NVS and pairing", "internal filesystem"],
          preservedOutsideFlash: ["TF card", "eFuses"],
          expectedFullMd5: targetMd5
        } : {},
        hardwareWriteAllowed: this.#candidate ? this.#allowCleanInstall || initialState !== "blank" : mode === "update" ? this.#writesEnabled : this.#freshEnabled,
        ...this.#candidate ? { candidateOnly: false, publicApproval: "APPROVED", backupSavedFileReimportRequired: !this.#productProtection && !(this.#allowCleanInstall && initialState === "blank"), supportedUpdate: "public alpha.3 app0 to alpha.3.1 only", blankHardwareQualification: this.#allowCleanInstall ? "HARDWARE_CHECKED_DEVICE_TEST_PENDING" : "UNVERIFIED_LOCKED" } : {},
        ...this.#productProtection ? { protectionPolicy: "R12_MINIMAL_PRIVATE_AND_ORIGINAL_STATE_V1", fullBackupRequired: false, offlineToolRequired: false, installationProtectionSavedReadbackRequired: true, postVerifyProtectedFrom: mode === "update" ? hex(APP_END) : null } : {},
        ...this.#automaticInstall ? {
          backupPolicy: "NOT_CAPTURED_USER_AUTHORIZED_INSTALL",
          backupSavedFileReimportRequired: false,
          requires: ["single installation request", "chip, capacity, security and same-device checks", "unchanged original Flash fingerprint", "verified release bytes"],
          interruption: "Keep USB connected. Stop on failure. Keep backups and do not switch an update to a fresh installation."
        } : {},
        deviceQualification: "DEVICE_PENDING",
        tfResources: "NOT_CHECKED"
      });
      this.#receipt.plan = this.#plan;
      this.#diagnostics?.check("plan", this.#plan);
      this.#diagnostics?.check("writeLock", !this.#plan.hardwareWriteAllowed);
      this.#set("PLAN_READY");
      return this.#plan;
    });
  }
  async #samePlannedDevice() {
    await this.#identity();
    requireSafe((await this.#metadata()).fingerprint === this.#fingerprint, "STALE_PLAN");
    if (this.#allowCleanInstall) requireSafe(await this.#driver.flashMd5(0, PINS.flashBytes) === this.#initialMd5, "BACKUP_STALE");
  }
  async captureBackup() {
    return this.#run(async () => {
      requireSafe(this.#candidate && this.#state === "PLAN_READY", "STATE");
      this.#set("BACKUP_READING");
      await this.#samePlannedDevice();
      const before = await this.#driver.flashMd5(0, PINS.flashBytes);
      const bytes = new Uint8Array(PINS.flashBytes);
      for (let at = 0; at < bytes.length; at += 65536) {
        this.#alive();
        const chunk = await this.#driver.readFlash(at, 65536);
        requireSafe(chunk.length === 65536, "READBACK");
        bytes.set(chunk, at);
        this.#emit("BACKUP_READING", { ...this.receipt(), backupProgress: (at + chunk.length) / bytes.length });
      }
      await this.#samePlannedDevice();
      requireSafe(md5(bytes) === before && await this.#driver.flashMd5(0, bytes.length) === before, "READBACK");
      this.#capturedSha256 = await sha256(bytes);
      this.#backupMd5 = void 0;
      this.#receipt.backup = "SAVED_FILE_REIMPORT_REQUIRED";
      this.#set("PLAN_READY");
      return bytes;
    });
  }
  async verifySavedBackup(input) {
    return this.#run(async () => {
      requireSafe(this.#candidate && this.#state === "PLAN_READY", "STATE");
      requireSafe(input instanceof Uint8Array && input.length === PINS.flashBytes, "BACKUP_FILE");
      const bytes = input.slice();
      this.#set("BACKUP_VERIFYING");
      await this.#samePlannedDevice();
      const digest = md5(bytes);
      if (this.#capturedSha256) requireSafe(await sha256(bytes) === this.#capturedSha256, "BACKUP_FILE");
      requireSafe(await this.#driver.flashMd5(0, bytes.length) === digest, "BACKUP_FILE");
      this.#backupMd5 = digest;
      this.#receipt.backup = "SAVED_FILE_REIMPORTED_AND_DEVICE_MD5_MATCHED";
      this.#set("PLAN_READY");
      return true;
    });
  }
  async execute({ backupConfirmed, tfRemoved, planConfirmed, eraseConfirmed = false, currentApp, protection } = {}) {
    return this.#run(async () => {
      requireSafe(this.#state === "PLAN_READY", "STATE");
      requireSafe(this.#automaticInstall || tfRemoved === true && planConfirmed === true, "BACKUP");
      const protectedPoint = this.#productProtection ? savedProtection(protection, { mode: this.#plan.mode, mac: this.#mac }) : void 0;
      requireSafe(this.#automaticInstall || this.#productProtection || backupConfirmed === true && protection === void 0, "BACKUP");
      const fresh = this.#plan.mode === "fresh";
      if (this.#automaticInstall) {
        requireSafe(protection === void 0, "BUILD_SCOPE");
        eraseConfirmed = fresh;
      }
      requireSafe(fresh || eraseConfirmed === false, "ERASE_FORBIDDEN");
      requireSafe(!fresh || eraseConfirmed === true, "ERASE_CONFIRM");
      if (this.#candidate) {
        requireSafe(this.#allowCleanInstall || this.#plan.initialState !== "blank", "UNQUALIFIED_BLANK");
        requireSafe(this.#automaticInstall || this.#productProtection || this.backupVerified, "BACKUP_FILE");
      } else requireSafe(this.#driver.kind === "simulation" || (fresh ? this.#freshEnabled : this.#writesEnabled), fresh ? "FRESH_DEVICE_PENDING" : "DEVICE_WRITES_LOCKED");
      this.#set("RECHECKING");
      await this.#identity();
      const metadata = await this.#metadata();
      requireSafe(metadata.fingerprint === this.#fingerprint, "STALE_PLAN");
      if (fresh && !this.#allowCleanInstall) await verifyInitialFlash(this.#driver, this.#plan.initialState);
      if (!fresh) {
        tableMatchesRelease(this.#release, metadata.table);
        requireSafe(`app${activeSlot(metadata.ota)}` === this.#plan.appSlot, "STALE_PLAN");
      }
      const offset = Number(this.#plan.appOffset);
      if (currentApp) {
        requireSafe(!fresh && currentApp instanceof Uint8Array && currentApp.length >= 24 && currentApp.length <= PINS.slotCapacity, "CURRENT_APP");
        const previous = currentApp.slice();
        requireSafe(await this.#driver.flashMd5(offset, previous.length) === md5(previous), "CURRENT_APP");
      }
      const protectedEnd = offset + Math.ceil(PINS.files["app.bin"].bytes / 4096) * 4096;
      const protectedRanges = fresh ? [] : [[0, offset], [protectedEnd, PINS.flashBytes - protectedEnd]];
      const before = [];
      for (const [start, size] of protectedRanges) before.push(await this.#driver.flashMd5(start, size));
      this.#alive();
      const originalMd5 = this.#automaticInstall ? this.#initialMd5 : this.#backupMd5;
      if (this.#candidate) {
        requireSafe(await this.#driver.flashMd5(0, PINS.flashBytes) === (protectedPoint?.originalMd5 ?? originalMd5), this.#productProtection ? "PROTECTION_STALE" : "BACKUP_STALE");
        await this.#driver.grantExclusiveMode({ route: this.#route, mode: this.#plan.mode, initialState: this.#plan.initialState, boardConfirmed: true, cleanInstall: this.#allowCleanInstall, automaticInstall: this.#automaticInstall, expectedMac: this.#mac, metadataFingerprint: this.#fingerprint, originalMd5, backupMd5: this.#backupMd5, protection });
      }
      if (fresh) {
        this.#receipt.eraseStarted = true;
        this.#set("ERASING");
        await this.#driver.eraseAll({ source: this.#plan.initialState, cleanInstall: this.#allowCleanInstall, automaticInstall: this.#automaticInstall, expectedOriginalMd5: originalMd5, expectedMac: this.#mac, backupConfirmed, tfRemoved, planConfirmed, eraseConfirmed, protection });
        this.#alive();
        requireSafe(await this.#driver.flashMd5(0, PINS.flashBytes) === PINS.blankFlashMd5, "ERASE_VERIFY");
        this.#receipt.erased = true;
      }
      this.#receipt.writeStarted = true;
      this.#set("WRITING");
      const totalWriteBytes = this.#plan.writes.reduce((sum, row) => sum + row.bytes, 0);
      let writtenBytes = 0;
      for (const row of this.#plan.writes) {
        this.#alive();
        const data = releaseFile(this.#release, row.name);
        requireSafe(data.length === row.bytes && await sha256(data) === PINS.files[row.name].sha256, "ASSET");
        await this.#driver.writeImage(row.offset, data, {
          mode: this.#plan.mode,
          slotOffset: offset,
          onErase: () => this.#set("ERASING"),
          onVerify: () => this.#set("VERIFYING"),
          progress: (value, bytes) => {
            this.#state = "WRITING";
            this.#receipt.status = "WRITING";
            this.#diagnostics?.stage("WRITING");
            const confirmedBytes = bytes ? writtenBytes + bytes.confirmedBytes : void 0;
            this.#emit("WRITING", {
              ...this.receipt(),
              progress: confirmedBytes === void 0 ? value : confirmedBytes / totalWriteBytes,
              ...bytes ? { confirmedBytes, totalWriteBytes } : {}
            });
          }
        });
        writtenBytes += row.bytes;
        if (fresh) {
          this.#alive();
          requireSafe(await this.#driver.flashMd5(row.offset, row.bytes) === PINS.files[row.name].md5, "VERIFY");
        }
      }
      this.#set("VERIFYING");
      for (const row of this.#plan.writes) {
        this.#alive();
        requireSafe(await this.#driver.flashMd5(row.offset, row.bytes) === PINS.files[row.name].md5, "VERIFY");
      }
      if (fresh) {
        const after = await this.#metadata();
        tableMatchesRelease(this.#release, after.table);
        requireSafe(after.table.slice(3072).every((b) => b === 255) && bytesEqual(after.ota, releaseFile(this.#release, "boot_app0.bin")) && activeSlot(after.ota) === 0, "READBACK");
        requireSafe(await this.#driver.flashMd5(0, PINS.flashBytes) === this.#plan.expectedFullMd5, "INITIALIZATION_VERIFY");
        await this.#identity();
        this.#receipt.fullFlashInitialized = true;
        this.#receipt.partitionOtaReadback = true;
      } else {
        const after = await this.#metadata();
        requireSafe(after.fingerprint === this.#fingerprint, "PROTECTED_CHANGED");
        for (let i = 0; i < protectedRanges.length; i++) {
          const [start, size] = protectedRanges[i];
          requireSafe(await this.#driver.flashMd5(start, size) === before[i], "PROTECTED_CHANGED");
        }
        this.#receipt.protectedRegionsUnchanged = true;
      }
      this.#alive();
      this.#receipt.independentVerification = true;
      this.#receipt.flashOutcome = "VERIFIED_CONTENT_BOOT_PENDING";
      this.#set("VERIFIED_BOOT_PENDING");
      return this.receipt();
    });
  }
  cancel(code = "CANCELLED") {
    this.#cancelled = true;
    this.#mac = void 0;
    this.#backupMd5 = void 0;
    this.#capturedSha256 = void 0;
    this.#fingerprint = void 0;
    this.#initialMd5 = void 0;
    this.#driver.cancel?.();
    this.#receipt.error = code;
    if (this.receipt().mutationStarted) this.#receipt.flashOutcome = "POSSIBLY_PARTIAL";
    this.#set("STOP");
  }
  async close() {
    this.#mac = void 0;
    this.#backupMd5 = void 0;
    this.#capturedSha256 = void 0;
    this.#fingerprint = void 0;
    this.#initialMd5 = void 0;
    try {
      await this.#driver.disconnect();
    } finally {
      this.#diagnostics?.check("cleanup", { sessionPrivateReferencesCleared: true, physicalMemoryErasureGuaranteed: false });
    }
  }
};

// src/release-platform.js
function desktopSerialStatus(environment) {
  const { userAgent = "", platform = "", mobile = false, maxTouchPoints = 0, secureContext = false, serialAvailable = false, serialPolicyAllowed = true } = environment;
  if (mobile || /Android|iPhone|iPad|iPod|Mobile/i.test(userAgent) || /Mac/i.test(platform) && maxTouchPoints > 1) return { qualified: false, reason: "MOBILE" };
  if (!secureContext) return { qualified: false, reason: "INSECURE_CONTEXT" };
  if (!serialPolicyAllowed) return { qualified: false, reason: "SERIAL_POLICY" };
  if (!serialAvailable) return { qualified: false, reason: "SERIAL_UNAVAILABLE" };
  return { qualified: true, reason: "CAPABLE_DESKTOP" };
}
function browserEnvironment() {
  return { userAgent: navigator.userAgent, platform: navigator.userAgentData?.platform || navigator.platform, mobile: navigator.userAgentData?.mobile === true, maxTouchPoints: navigator.maxTouchPoints || 0, secureContext: isSecureContext, serialAvailable: typeof navigator.serial?.requestPort === "function", serialPolicyAllowed: (document.permissionsPolicy || document.featurePolicy)?.allowsFeature?.("serial") !== false };
}
var browserIsQualified = () => desktopSerialStatus(browserEnvironment()).qualified;
function publicErrorCode(error) {
  if (typeof error?.code === "string" && /^[A-Z_0-9]{1,48}$/.test(error.code)) return error.code;
  if (error?.name === "NotFoundError") return "PORT_SELECTION_CANCELLED";
  if (["SecurityError", "NotAllowedError"].includes(error?.name)) return "SERIAL_PERMISSION_DENIED";
  return "IO";
}

// src/one-click-install.js
var downloadPins = { ...PINS.documents, ...PINS.files };
var DOWNLOAD_BYTES = Object.values(downloadPins).reduce((sum, p) => sum + p.bytes, 0);
async function runOneClickInstall({ route, requestDriver, diagnostics, base, fetcher, onState = () => {
} }) {
  let driver, session, downloader, receipt, failure;
  const emit = (state, detail = {}) => onState(state, detail);
  try {
    requireSafe(["fresh", "update"].includes(route), "BUILD_SCOPE");
    const selection = requestDriver(diagnostics);
    emit("SELECTING");
    driver = await selection;
    emit("DOWNLOADING", { receivedBytes: 0, totalBytes: DOWNLOAD_BYTES });
    const received = /* @__PURE__ */ new Map();
    downloader = new ReleaseDownloader({ base, fetcher, onProgress: (p) => {
      if (p.file && Number.isInteger(p.receivedBytes)) received.set(p.file, p.receivedBytes);
      const receivedBytes = [...received.values()].reduce((sum, n) => sum + n, 0);
      emit(
        ["VERIFYING", "VERIFYING_RELEASE", "READY"].includes(p.stage) ? "CHECKING_FILES" : "DOWNLOADING",
        { receivedBytes, totalBytes: DOWNLOAD_BYTES, file: p.file }
      );
    } });
    const release = await downloader.load();
    session = new InstallSession(driver, release, {
      route,
      candidate: true,
      bindSelectedIdentity: true,
      allowCleanInstall: true,
      automaticInstall: true,
      diagnostics,
      onState: (state, r) => {
        if (state !== "STOP") emit(state, r);
      }
    });
    await session.prepare({});
    receipt = await session.execute();
    requireSafe(receipt.independentVerification === true && session.state === "VERIFIED_BOOT_PENDING", "VERIFY");
  } catch (error) {
    failure = { code: publicErrorCode(error), download: error.detail };
    diagnostics.error(error);
    receipt = session?.receipt();
  } finally {
    downloader?.dispose();
    if (driver) {
      emit("CLOSING");
      try {
        if (session) await session.close();
        else await driver.disconnect();
      } catch (error) {
        failure = { code: "SERIAL_CLOSE", previousError: failure?.code };
        diagnostics.error(error);
      }
    }
  }
  const result = {
    ...receipt || {},
    status: failure ? "FAILED" : "COMPLETE",
    serialClosed: driver ? !failure || failure.code !== "SERIAL_CLOSE" : false,
    ...failure ? { error: failure.code, failure } : {},
    diagnostics: diagnostics.snapshot()
  };
  if (!failure) {
    requireSafe(result.independentVerification && result.serialClosed, "COMPLETION");
    emit("COMPLETE", result);
  } else emit(failure.code === "PORT_SELECTION_CANCELLED" ? "CANCELLED" : "FAILED", result);
  return result;
}

// src/one-click-ui.js
var actions = {
  SELECTING: "\u8BF7\u9009\u62E9\u8FD9\u5757\u5FAE\u96EA\u677F\uFF0C\u518D\u70B9\u6D4F\u89C8\u5668\u7684\u300C\u8FDE\u63A5\u300D\u3002",
  DOWNLOADING: "\u6B63\u5728\u4E0B\u8F7D\u5B89\u88C5\u6587\u4EF6",
  CHECKING_FILES: "\u6B63\u5728\u68C0\u67E5\u5B89\u88C5\u6587\u4EF6",
  CONNECTING: "\u6B63\u5728\u8FDE\u63A5\u8BBE\u5907",
  CHECKING: "\u6B63\u5728\u68C0\u67E5\u8BBE\u5907",
  PLAN_READY: "\u6B63\u5728\u51C6\u5907\u5B89\u88C5",
  RECHECKING: "\u6B63\u5728\u68C0\u67E5\u8BBE\u5907",
  ERASING: "\u6B63\u5728\u6E05\u9664\u65E7\u7CFB\u7EDF",
  WRITING: "\u6B63\u5728\u5199\u5165\u8349\u7A3F\u673A",
  VERIFYING: "\u6B63\u5728\u68C0\u67E5\u5B89\u88C5\u7ED3\u679C",
  VERIFIED_BOOT_PENDING: "\u68C0\u67E5\u901A\u8FC7\uFF0C\u6B63\u5728\u7ED3\u675F\u5B89\u88C5",
  CLOSING: "\u6B63\u5728\u7ED3\u675F\u5B89\u88C5",
  CANCELLED: "\u5DF2\u53D6\u6D88\u9009\u62E9\u8BBE\u5907\u3002\u518D\u6B21\u70B9\u51FB\u300C\u5B89\u88C5\u8349\u7A3F\u673A\u300D\u5373\u53EF\u91CD\u8BD5\u3002",
  COMPLETE: "100%\u3000\u5B89\u88C5\u5B8C\u6210\u3002\u73B0\u5728\u53EF\u4EE5\u62D4\u4E0B USB \u7EBF\u3002"
};
function errorNextStep(code) {
  if (code === "ALREADY_CURRENT") return "\u5DF2\u5B89\u88C5\u5FAE\u96EA Alpha 3.1\uFF0C\u65E0\u9700\u91CD\u590D\u5B89\u88C5\u3002\u672A\u5199\u5165\u3002";
  if (code === "USE_UPGRADE") return "\u68C0\u6D4B\u5230\u516C\u5F00\u7248 Alpha 3\u3002\u672A\u5199\u5165\u3002\u8BF7\u5148\u4FDD\u5B58\u6587\u7A3F\u5E76\u5907\u4EFD\u6574\u5361\uFF0C\u518D\u9009\u62E9\u300C\u4ECE Alpha 3 \u5347\u7EA7\u300D\u3002";
  if (["UNQUALIFIED_FIRMWARE", "UNQUALIFIED_SLOT", "OTA", "PARTITIONS"].includes(code))
    return "\u7248\u672C\u3001\u5206\u533A\u6216\u6D3B\u52A8\u69FD\u4E0D\u7B26\u5408\u8981\u6C42\uFF0C\u5DF2\u5728\u5199\u5165\u524D\u505C\u6B62\u3002\u4EC5\u652F\u6301\u516C\u5F00\u7248 Alpha 3 \u7684\u6D3B\u52A8\u69FD app0 \u5347\u7EA7\u3002\u8BF7\u4FDD\u7559\u539F\u5361\u548C\u5907\u4EFD\uFF0C\u4E0D\u8981\u6539\u9009\u9996\u6B21\u5B89\u88C5\u3002";
  if (code === "SERIAL_CLOSE") return "\u5B89\u88C5\u8FD8\u6CA1\u6709\u6B63\u5E38\u7ED3\u675F\u3002\u8BF7\u4FDD\u6301 USB \u7EBF\u8FDE\u63A5\uFF0C\u5173\u95ED\u672C\u9875\u548C\u5176\u4ED6\u6B63\u5728\u8FDE\u63A5\u8FD9\u5757\u677F\u7684\u7A0B\u5E8F\uFF0C\u518D\u91CD\u65B0\u6253\u5F00\u6B64\u9875\u5B89\u88C5\u3002";
  if (["DOWNLOAD", "ASSET", "IMAGE"].includes(code)) return "\u5B89\u88C5\u6587\u4EF6\u672A\u80FD\u4E0B\u8F7D\u6216\u68C0\u67E5\u901A\u8FC7\u3002\u8BF7\u68C0\u67E5\u7F51\u7EDC\u540E\uFF0C\u518D\u70B9\u300C\u5B89\u88C5\u8349\u7A3F\u673A\u300D\u91CD\u8BD5\u3002";
  if (["CHIP", "FLASH", "USB_TRANSPORT", "SECURITY"].includes(code)) return "\u8BBE\u5907\u68C0\u67E5\u672A\u901A\u8FC7\u3002\u8BF7\u6838\u5BF9\u677F\u4E0A\u7684\u578B\u53F7\u662F\u5426\u4E3A\u5FAE\u96EA ESP32-S3-RLCD-4.2\uFF0816 MB\uFF09\uFF0C\u5E76\u4FDD\u7559\u9519\u8BEF\u7F16\u53F7\uFF0C\u5411\u9879\u76EE\u53CD\u9988\u3002";
  if (code === "SERIAL_PERMISSION_DENIED") return "\u8BF7\u5728\u7535\u8111\u4E0A\u7528 Chrome \u6216 Edge \u6253\u5F00\u672C\u9875\uFF0C\u5E76\u5728\u6D4F\u89C8\u5668\u5F39\u51FA\u7684\u7A97\u53E3\u4E2D\u5141\u8BB8\u8FDE\u63A5\u8BBE\u5907\u3002";
  if (["CONNECTION", "TIMEOUT", "PROTOCOL"].includes(code)) return "\u8BF7\u4FDD\u6301 USB \u7EBF\u8FDE\u63A5\uFF0C\u5173\u95ED\u5176\u4ED6\u5B89\u88C5\u9875\u9762\u548C\u6B63\u5728\u8FDE\u63A5\u8FD9\u5757\u677F\u7684\u7A0B\u5E8F\uFF0C\u518D\u91CD\u65B0\u6253\u5F00\u672C\u9875\u5B89\u88C5\u3002\u8FDE\u63A5\u7A97\u53E3\u6CA1\u6709\u8BBE\u5907\u65F6\uFF0C\u6309\u4E0B\u65B9\u5E2E\u52A9\u64CD\u4F5C\u3002";
  if (["BACKUP_STALE", "STALE_PLAN", "IDENTITY"].includes(code)) return "\u68C0\u67E5\u671F\u95F4\u8BBE\u5907\u72B6\u6001\u53D1\u751F\u53D8\u5316\u3002\u8BF7\u4FDD\u6301 USB \u7EBF\u8FDE\u63A5\uFF0C\u5173\u95ED\u672C\u9875\uFF0C\u518D\u91CD\u65B0\u6253\u5F00\u5E76\u9009\u62E9\u540C\u4E00\u5757\u677F\u5B89\u88C5\u3002";
  return "\u8BF7\u4FDD\u6301 USB \u7EBF\u8FDE\u63A5\uFF0C\u5173\u95ED\u672C\u9875\u548C\u5176\u4ED6\u6B63\u5728\u8FDE\u63A5\u8FD9\u5757\u677F\u7684\u7A0B\u5E8F\uFF0C\u518D\u91CD\u65B0\u6253\u5F00\u672C\u9875\u5B89\u88C5\uFF1B\u518D\u6B21\u5931\u8D25\u65F6\uFF0C\u4FDD\u7559\u9519\u8BEF\u7F16\u53F7\uFF0C\u5411\u9879\u76EE\u53CD\u9988\u3002";
}
function phaseProgress(state, detail = {}) {
  if (state === "COMPLETE" && detail.independentVerification === true && detail.serialClosed === true)
    return { visible: true, complete: true, value: 1, total: 1, label: "\u5B89\u88C5\u5B8C\u6210", percent: 100 };
  const downloading = state === "DOWNLOADING", writing = state === "WRITING";
  const value = downloading ? detail.receivedBytes : detail.confirmedBytes;
  const total = downloading ? detail.totalBytes : detail.totalWriteBytes;
  if (!downloading && !writing || !Number.isSafeInteger(value) || !Number.isSafeInteger(total) || value < 0 || total <= 0 || value >= total)
    return { visible: false };
  return {
    visible: true,
    complete: false,
    value,
    total,
    label: downloading ? "\u4E0B\u8F7D\u8FDB\u5EA6" : "\u5199\u5165\u8FDB\u5EA6",
    percent: Math.floor(value * 100 / total)
  };
}
var automaticStates = /* @__PURE__ */ new Set([
  "DOWNLOADING",
  "CHECKING_FILES",
  "CONNECTING",
  "CHECKING",
  "PLAN_READY",
  "RECHECKING",
  "ERASING",
  "WRITING",
  "VERIFYING",
  "VERIFIED_BOOT_PENDING",
  "CLOSING"
]);
function installationView(state, detail = {}) {
  const progress = phaseProgress(state, detail);
  if (state === "COMPLETE" && !progress.complete) return installationView("FAILED", { error: "COMPLETION" });
  let status = actions[state] || "\u5B89\u88C5\u672A\u5B8C\u6210";
  if (state === "WRITING" && detail.confirmedBytes >= detail.totalWriteBytes && detail.totalWriteBytes > 0)
    status = "\u5199\u5165\u5B8C\u6210\uFF0C\u6B63\u5728\u68C0\u67E5\u5B89\u88C5\u7ED3\u679C";
  if (state === "DOWNLOADING" && detail.receivedBytes >= detail.totalBytes && detail.totalBytes > 0)
    status = "\u4E0B\u8F7D\u5B8C\u6210\uFF0C\u6B63\u5728\u68C0\u67E5\u5B89\u88C5\u6587\u4EF6";
  const waiting = automaticStates.has(state) && !progress.visible;
  return {
    state,
    status,
    progress,
    waiting,
    error: detail.error,
    connectionNote: waiting ? "\u8BF7\u8010\u5FC3\u7B49\u5F85\uFF0C\u8BF7\u4FDD\u6301 USB \u7EBF\u8FDE\u63A5\u3002" : "\u8BF7\u4FDD\u6301 USB \u7EBF\u8FDE\u63A5",
    showConnectionNote: !["SELECTING", "CANCELLED", "COMPLETE"].includes(state)
  };
}
function startOneClickUI({ requestDriver, build, sourceCommit, tfDownload, fetcher }) {
  const $ = (id) => document.getElementById(id);
  let busy = false;
  const qualified = browserIsQualified();
  if (!qualified) {
    $("environment").textContent = "\u8BF7\u5728\u7535\u8111\u4E0A\u7528 Chrome \u6216 Edge \u6253\u5F00\u672C\u9875\u5B89\u88C5\u3002\u5B58\u50A8\u5361\u8D44\u6599\u4ECD\u53EF\u76F4\u63A5\u4E0B\u8F7D\u3002";
    $("install").disabled = true;
  }
  $("copy-code").addEventListener("click", async () => {
    try {
      await navigator.clipboard.writeText(tfDownload.code);
      $("copy-result").textContent = "\u5DF2\u590D\u5236";
    } catch {
      $("copy-result").textContent = "\u8BF7\u9009\u4E2D\u65C1\u8FB9\u7684\u63D0\u53D6\u7801\uFF0C\u6309 Ctrl+C \u590D\u5236\uFF08Mac \u6309 \u2318C\uFF09\u3002";
    }
  });
  $("version").textContent = "\u5FAE\u96EA Alpha 3.1";
  $("version").dataset.build = build;
  const showDeviceHelp = () => {
    $("device-help").hidden = false;
    $("board-diagram").src = $("board-diagram").dataset.src;
    $("empty-list").hidden = true;
    $("device-help").focus();
  };
  $("empty-list").addEventListener("click", showDeviceHelp);
  $("port").addEventListener("click", showDeviceHelp);
  if (qualified) $("install").disabled = false;
  if (location.hash === "#device-help" || location.hash === "#port") showDeviceHelp();
  window.addEventListener("hashchange", () => {
    if (location.hash === "#device-help" && !busy) showDeviceHelp();
  });
  let route;
  function selectRoute() {
    if (busy) return;
    const hash = location.hash;
    const next = ["#upgrade", "#backup"].includes(hash) ? "update" : ["#first", "#card-title", "#newcard"].includes(hash) ? "fresh" : null;
    if (next !== route) {
      $("status-panel").hidden = true;
      $("install").hidden = false;
      $("connection").hidden = !next;
      $("fresh-guide").hidden = next !== "fresh";
      $("upgrade-guide").hidden = next !== "update";
      $("fresh-start").hidden = next !== "fresh";
      $("upgrade-start").hidden = next !== "update";
      $("board-warning").textContent = next === "update" ? "\u4EC5\u5347\u7EA7\u516C\u5F00\u7248 Alpha 3\uFF08\u6D3B\u52A8\u69FD app0\uFF09\u3002\u68C0\u67E5\u4E0D\u901A\u8FC7\u5373\u505C\u6B62\uFF0C\u4E0D\u4F1A\u6E05\u7A7A\u5B89\u88C5\u3002" : "\u9996\u6B21\u5B89\u88C5\u5C06\u6E05\u7A7A\u6574\u4E2A\u5185\u90E8\u95EA\u5B58\uFF0C\u5305\u62EC\u539F\u6709\u8BBE\u7F6E\u548C\u914D\u5BF9\u3002\u8BF7\u5148\u5907\u4EFD\uFF0C\u53D6\u51FA TF \u5361\u3002";
      $("install").dataset.route = next || "";
      route = next;
    }
    for (const link of document.querySelectorAll(".choices a")) {
      if (route && link.dataset.route === route) link.setAttribute("aria-current", "step");
      else link.removeAttribute("aria-current");
    }
  }
  selectRoute();
  window.addEventListener("hashchange", selectRoute);
  $("install").addEventListener("click", async () => {
    if (busy || !qualified || !route || $("connection").hidden) return;
    const requested = route;
    const initialHash = location.hash;
    $("choices").inert = true;
    busy = true;
    $("install").disabled = true;
    $("device-help").hidden = true;
    $("empty-list").hidden = true;
    $("status-panel").hidden = false;
    const diagnostics = new Diagnostics({
      build,
      sourceCommit,
      originType: "https-public",
      origin: location.origin,
      mode: "one-click-install",
      simulation: false
    });
    const render = (state, detail = {}) => {
      const view = installationView(state, detail);
      state = view.state;
      $("status-panel").dataset.state = state;
      $("status").textContent = view.status;
      $("waiting-indicator").hidden = !view.waiting;
      $("keep-connected").hidden = !view.showConnectionNote;
      $("keep-connected").textContent = view.connectionNote;
      $("success-help").hidden = state !== "COMPLETE";
      $("error-detail").textContent = "";
      $("diagnostic-info").hidden = true;
      const progress = view.progress;
      $("progress-wrap").hidden = !progress.visible;
      if (progress.visible) {
        $("progress").max = progress.total;
        $("progress").value = progress.value;
        $("progress").setAttribute("aria-label", progress.label);
        $("progress-label").hidden = progress.complete;
        $("progress-value").textContent = progress.complete ? "" : `${progress.label} ${progress.percent}%`;
        $("byte-count").textContent = progress.complete ? "" : `${progress.value.toLocaleString("zh-CN")} / ${progress.total.toLocaleString("zh-CN")} \u5B57\u8282`;
      }
      if (state === "FAILED") {
        $("error-detail").textContent = detail.mutationStarted ? "\u5B89\u88C5\u672A\u80FD\u786E\u8BA4\u5B8C\u6210\u3002\u8BF7\u4FDD\u6301\u8FDE\u63A5\u5E76\u4FDD\u7559\u5907\u4EFD\u548C\u9519\u8BEF\u7F16\u53F7\uFF0C\u4E0D\u8981\u81EA\u52A8\u91CD\u8BD5\u3001\u5207\u6362\u5230\u9996\u6B21\u5B89\u88C5\u6216\u5F3A\u5236\u91CD\u542F\u3002" : errorNextStep(view.error);
        $("diagnostic-info").hidden = false;
        $("error-code").textContent = "\u9519\u8BEF\u7F16\u53F7\uFF1A" + view.error;
        $("empty-list").hidden = !["CONNECTION", "TIMEOUT", "PROTOCOL"].includes(view.error);
      }
      if (state === "CANCELLED") $("empty-list").hidden = false;
      if (state === "COMPLETE") $("install").hidden = true;
    };
    try {
      await runOneClickInstall({
        route: requested,
        requestDriver,
        diagnostics,
        fetcher,
        base: new URL(PINS.directory, document.baseURI),
        onState: render
      });
    } catch (error) {
      render("FAILED", { error: publicErrorCode(error) });
    } finally {
      $("waiting-indicator").hidden = true;
      if (location.hash !== initialHash) history.replaceState(null, "", initialHash);
      $("choices").inert = false;
      busy = false;
      $("install").disabled = !qualified;
    }
  });
}

// src/rom.js
var OP = Object.freeze({ FLASH_BEGIN: 2, FLASH_DATA: 3, SYNC: 8, WRITE_REG: 9, READ_REG: 10, SPI_PARAMS: 11, SPI_ATTACH: 13, READ_FLASH_SLOW: 14, MD5: 19, SECURITY: 20 });
function parseSecurity(data) {
  requireSafe(data.length === 20, "SECURITY");
  requireSafe(u32(data, 12) === 9, "CHIP");
  const flags = u32(data), count = data[4];
  requireSafe((flags & ~2047) === 0 && count <= 7, "SECURITY");
  const encryption = (count.toString(2).split("1").length - 1) % 2 === 1;
  requireSafe((flags & 5) === 0 && !encryption, "SECURITY");
  return {
    chip: "ESP32-S3",
    securityKnown: true,
    secureBoot: false,
    flashEncryption: false,
    securityRule: "ESP32S3_ROM20_ESPt531_V1",
    securityFlags: flags,
    cryptCount: count,
    romChipId: u32(data, 12)
  };
}
var S3Rom = class {
  kind = "hardware";
  #wire;
  #fatal = false;
  #connected = false;
  #inFlight = false;
  #writesAllowed;
  #writeUsed = false;
  #firstAllowed;
  #firstStage = "IDLE";
  #firstNext = 0;
  #candidate;
  #candidateMode;
  #cleanInstall = false;
  #grantedBackupMd5;
  #mutationStarted = false;
  #automaticInstall = false;
  get flashMutationStarted() {
    return this.#mutationStarted;
  }
  #recoveryAllowed;
  #recoveryStage = "IDLE";
  #recoveryHandle;
  #recoveryImage;
  #recoveryManifest;
  #diagnostics;
  constructor(wire, { allowUpdate = false, allowFirstInstall = false, candidate = false, allowRecovery = false, diagnostics } = {}) {
    this.#diagnostics = diagnostics;
    requireSafe(!(allowUpdate && allowFirstInstall), "BUILD_SCOPE");
    requireSafe(!(candidate && (allowUpdate || allowFirstInstall)), "BUILD_SCOPE");
    requireSafe(!(allowRecovery && (candidate || allowUpdate || allowFirstInstall)), "BUILD_SCOPE");
    this.#recoveryAllowed = allowRecovery;
    this.#candidate = candidate;
    this.#wire = wire;
    this.#writesAllowed = allowUpdate;
    this.#firstAllowed = allowFirstInstall;
  }
  #alive() {
    requireSafe(!this.#fatal, "STATE");
  }
  async #reply(op, dataBytes, timeout) {
    const packet = await this.#wire.read(timeout);
    requireSafe(packet.length === 8 + dataBytes + 4 && packet[0] === 1 && packet[1] === op && (packet[2] | packet[3] << 8) === dataBytes + 4, "PROTOCOL");
    requireSafe(packet[8 + dataBytes] === 0, "ROM_STATUS");
    this.#diagnostics?.command(op, "acceptedReplies");
    return { value: u32(packet, 4), data: packet.slice(8, 8 + dataBytes) };
  }
  async #command(op, payload = new Uint8Array(), { dataBytes = 0, checksum = 0, timeout = 1e4, responses = 1 } = {}) {
    this.#alive();
    requireSafe(!this.#inFlight, "BUSY");
    this.#inFlight = true;
    this.#diagnostics?.pending(1);
    try {
      requireSafe(Object.values(OP).includes(op) && payload.length <= 1040, "PROTOCOL");
      const header = new Uint8Array(8);
      header[1] = op;
      new DataView(header.buffer).setUint16(2, payload.length, true);
      new DataView(header.buffer).setUint32(4, checksum, true);
      this.#diagnostics?.command(op, "attempted");
      if (op === OP.FLASH_BEGIN || op === OP.FLASH_DATA) {
        this.#mutationStarted = true;
      }
      await this.#wire.write(concat(header, payload));
      this.#diagnostics?.command(op, "sent");
      let reply;
      for (let i = 0; i < responses; i++) {
        reply = await this.#reply(op, dataBytes, timeout);
        if (op === OP.SYNC) requireSafe(reply.value !== 0, "STUB");
      }
      return reply;
    } catch (error) {
      this.#fatal = true;
      this.#diagnostics?.error(error);
      throw error instanceof Stop ? error : new Stop("IO");
    } finally {
      this.#inFlight = false;
      this.#diagnostics?.pending(-1);
    }
  }
  async #readReg(address) {
    return (await this.#command(OP.READ_REG, le32(address))).value;
  }
  async #writeReg(address, value) {
    requireSafe([1610645680, 1610645656, 1610645688, 1610645684, 1610620928, 1610620952, 1610620960, 1610620968, 1610621016].includes(address), "REGISTER");
    await this.#command(OP.WRITE_REG, le32(address, value, 4294967295, 0));
  }
  async #security() {
    return parseSecurity((await this.#command(OP.SECURITY, new Uint8Array(), { dataBytes: 20 })).data);
  }
  async #flashId() {
    const usr = await this.#readReg(1610620952), usr2 = await this.#readReg(1610620960);
    await this.#writeReg(1610620968, 23);
    await this.#writeReg(1610620952, 2415919104);
    await this.#writeReg(1610620960, 1879048351);
    await this.#writeReg(1610621016, 0);
    await this.#writeReg(1610620928, 1 << 18);
    let complete = false;
    for (let poll = 0; poll < 10; poll++) {
      if ((await this.#readReg(1610620928) & 1 << 18) === 0) {
        complete = true;
        break;
      }
    }
    requireSafe(complete, "FLASH");
    const id = await this.#readReg(1610621016);
    await this.#writeReg(1610620952, usr);
    await this.#writeReg(1610620960, usr2);
    requireSafe((id & 255) !== 0 && (id & 255) !== 255 && [24, 56].includes(id >>> 16 & 255), "FLASH");
    return PINS.flashBytes;
  }
  async connect() {
    this.#alive();
    requireSafe(!this.#connected, "STATE");
    try {
      const usb = this.#wire.getInfo();
      requireSafe(usb.usbVendorId === 12346 && usb.usbProductId === 4097, "USB_TRANSPORT");
      await this.#wire.connect();
      await this.#command(OP.SYNC, concat(Uint8Array.of(7, 7, 18, 32), new Uint8Array(32).fill(85)), { responses: 8 });
      await this.#security();
      await this.#writeReg(1610645680, 1356348065);
      await this.#writeReg(1610645656, 0);
      await this.#writeReg(1610645680, 0);
      await this.#writeReg(1610645688, 2401055018);
      await this.#writeReg(1610645684, (await this.#readReg(1610645684) | 2147483648) >>> 0);
      await this.#writeReg(1610645688, 0);
      await this.#command(OP.SPI_ATTACH, le32(0, 0));
      await this.#flashId();
      await this.#command(OP.SPI_PARAMS, le32(0, PINS.flashBytes, 65536, 4096, 256, 65535));
      this.#connected = true;
    } catch (error) {
      this.#fatal = true;
      throw error;
    }
  }
  async identity() {
    this.#alive();
    requireSafe(this.#connected, "STATE");
    try {
      const security = await this.#security();
      const flashBytes = await this.#flashId();
      const lo = await this.#readReg(1610641476), hi = await this.#readReg(1610641480);
      const mac = [hi >>> 8 & 255, hi & 255, lo >>> 24, lo >>> 16 & 255, lo >>> 8 & 255, lo & 255].map((v) => v.toString(16).padStart(2, "0")).join(":");
      this.#diagnostics?.check("chip", security.chip);
      this.#diagnostics?.check("flashBytes", flashBytes);
      this.#diagnostics?.check("security", { known: security.securityKnown, secureBoot: security.secureBoot, flashEncryption: security.flashEncryption, rule: security.securityRule, flags: security.securityFlags, cryptCount: security.cryptCount, romChipId: security.romChipId });
      return { ...security, flashBytes, mac };
    } catch (error) {
      this.#fatal = true;
      throw error;
    }
  }
  #range(offset, size) {
    this.#alive();
    requireSafe(this.#connected && Number.isSafeInteger(offset) && Number.isSafeInteger(size) && offset >= 0 && size > 0 && offset + size <= PINS.flashBytes, "RANGE");
  }
  async readFlash(offset, size) {
    this.#range(offset, size);
    const out = new Uint8Array(size);
    for (let at = 0; at < size; at += 64) {
      const n = Math.min(64, size - at);
      const { data } = await this.#command(OP.READ_FLASH_SLOW, le32(offset + at, n), { dataBytes: 64 });
      out.set(data.slice(0, n), at);
    }
    return out;
  }
  async flashMd5(offset, size) {
    this.#range(offset, size);
    const { data } = await this.#command(OP.MD5, le32(offset, size, 0, 0), { dataBytes: 32, timeout: 12e4 });
    const digest = new TextDecoder("ascii").decode(data).toLowerCase();
    try {
      requireSafe(/^[a-f0-9]{32}$/.test(digest), "PROTOCOL");
    } catch (error) {
      this.#fatal = true;
      throw error;
    }
    return digest;
  }
  async grantExclusiveMode({ mode, route, initialState, boardConfirmed, cleanInstall = false, automaticInstall = false, expectedMac, metadataFingerprint, originalMd5, backupMd5, protection }) {
    this.#alive();
    requireSafe(this.#candidate && this.#connected && this.#candidateMode === void 0 && !this.#writesAllowed && !this.#firstAllowed && !this.#writeUsed, "BUILD_SCOPE");
    this.#candidateMode = "RESERVING";
    try {
      requireSafe(["update", "fresh"].includes(mode) && route === mode, "BUILD_SCOPE");
      requireSafe(!automaticInstall || cleanInstall && protection === void 0, "BUILD_SCOPE");
      if (automaticInstall) backupMd5 = originalMd5;
      const identity = await this.identity();
      requireSafe(normalizeMac(identity.mac) === normalizeMac(expectedMac), "IDENTITY");
      if (protection !== void 0) {
        const p = savedProtection(protection, { mode, mac: normalizeMac(expectedMac) });
        sameOriginalIdentity(identity, p.device);
        backupMd5 = p.originalMd5;
      }
      const table = await this.readFlash(32768, 4096), ota = await this.readFlash(57344, 8192);
      requireSafe(await this.flashMd5(32768, 4096) === md5(table) && await this.flashMd5(57344, 8192) === md5(ota), "READBACK");
      requireSafe(`${await sha256(table)}:${await sha256(ota)}` === metadataFingerprint, "STALE_PLAN");
      requireSafe(/^[a-f0-9]{32}$/.test(backupMd5) && await this.flashMd5(0, PINS.flashBytes) === backupMd5, "BACKUP_STALE");
      if (mode === "update") {
        requireSafe(initialState === "compatible-draftor", "UNKNOWN");
        checkPartitions(table);
        requireSafe(await sha256(table.slice(0, 3072)) === PRIOR["partitions.bin"].sha256, "PARTITIONS");
        requireSafe(activeSlot(ota) === 0, "UNQUALIFIED_SLOT");
        await requireAlpha3(this);
        this.#writesAllowed = true;
      } else {
        if (cleanInstall) {
          requireSafe(boardConfirmed === true && cleanStateAllowed(initialState) && protection === void 0, "BOARD_CONFIRM");
          requireSafe(initialState !== "blank" || backupMd5 === PINS.blankFlashMd5, "BACKUP_STALE");
          this.#cleanInstall = true;
          this.#grantedBackupMd5 = backupMd5;
        } else {
          requireSafe(initialState === "waveshare-factory-20260120", "UNQUALIFIED_BLANK");
          await verifyInitialFlash(this, initialState);
        }
        this.#firstAllowed = true;
      }
      requireSafe(!(this.#writesAllowed && this.#firstAllowed), "BUILD_SCOPE");
      this.#automaticInstall = automaticInstall;
      this.#candidateMode = mode;
    } catch (error) {
      this.#fatal = true;
      throw error;
    }
  }
  async grantRecovery(handle, { boardConfirmed, tfRemoved, restoreConfirmed } = {}) {
    this.#alive();
    requireSafe(this.#recoveryAllowed && !this.#candidate && !this.#writesAllowed && !this.#firstAllowed && this.#connected && !this.#writeUsed && this.#recoveryStage === "IDLE", "DEVICE_WRITES_LOCKED");
    this.#recoveryStage = "RESERVING";
    try {
      requireSafe(boardConfirmed === true && tfRemoved === true && restoreConfirmed === true, "RESTORE_CONFIRM");
      const { manifest, image } = recoverySnapshot(handle);
      this.#recoveryImage = image;
      this.#recoveryManifest = manifest;
      this.#recoveryHandle = handle;
      requireSafe(image.length === PINS.flashBytes && await sha256(image) === manifest.image.sha256, "PACKAGE_HASH");
      sameOriginalIdentity(await this.identity(), manifest.device);
      this.#diagnostics?.check("originalIdentityMatch", true);
      this.#recoveryStage = "READY_FOR_CONFIRMATION";
    } catch (error) {
      this.#fatal = true;
      this.#clearRecovery();
      throw error;
    }
  }
  async restoreRecovery({ progress = () => {
  } } = {}) {
    this.#alive();
    requireSafe(this.#recoveryAllowed && this.#recoveryStage === "READY_FOR_CONFIRMATION" && !this.#writeUsed, "STATE");
    this.#writeUsed = true;
    this.#recoveryStage = "RESTORING";
    try {
      recoverySummary(this.#recoveryHandle);
      const data = this.#recoveryImage, manifest = this.#recoveryManifest;
      requireSafe(data?.length === PINS.flashBytes && await sha256(data) === manifest.image.sha256, "PACKAGE_HASH");
      sameOriginalIdentity(await this.identity(), manifest.device);
      this.#alive();
      this.#diagnostics?.stage("RESTORING");
      await this.#command(OP.FLASH_BEGIN, le32(PINS.flashBytes, PINS.flashBytes / 1024, 1024, 0, 0), { timeout: 48e4 });
      requireSafe(await this.flashMd5(0, PINS.flashBytes) === PINS.blankFlashMd5, "ERASE_VERIFY");
      for (let sequence = 0; sequence < PINS.flashBytes / 1024; sequence++) {
        const block = data.subarray(sequence * 1024, (sequence + 1) * 1024);
        await this.#command(OP.FLASH_DATA, concat(le32(1024, sequence, 0, 0), block), { checksum: block.reduce((n, b) => n ^ b, 239) });
        if (sequence % 32 === 0 || sequence === 16383) progress((sequence + 1) / 16384);
      }
      this.#recoveryStage = "VERIFYING";
      this.#diagnostics?.stage("VERIFYING");
      const verification = await this.verifyRecoveryImage(this.#recoveryHandle);
      this.#recoveryStage = "VERIFIED_BOOT_PENDING";
      this.#diagnostics?.stage("VERIFIED_BOOT_PENDING");
      return verification;
    } catch (error) {
      this.#fatal = true;
      this.#recoveryStage = "STOP";
      this.#diagnostics?.error(error);
      throw error;
    } finally {
      this.#clearRecovery();
    }
  }
  async verifyRecoveryImage(handle) {
    this.#alive();
    const { manifest, image } = recoverySnapshot(handle);
    try {
      sameOriginalIdentity(await this.identity(), manifest.device);
      this.#diagnostics?.check("originalIdentityMatch", true);
      const full = await this.flashMd5(0, PINS.flashBytes) === manifest.image.md5;
      this.#diagnostics?.check("fullFlashMd5Match", full);
      requireSafe(full, "RESTORE_VERIFY");
      for (const [kind, range] of [["partition", manifest.original.partition], ["ota", manifest.original.ota]]) {
        if (range.applicable === false) {
          this.#diagnostics?.check("otaRead", "NOT_APPLICABLE_FACTORY");
          this.#diagnostics?.check("otaMd5Match", "NOT_APPLICABLE_FACTORY");
          continue;
        }
        const read = await this.readFlash(range.offset, range.bytes);
        this.#diagnostics?.check(`${kind}Read`, true);
        const match = md5(read) === await this.flashMd5(range.offset, range.bytes) && await sha256(read) === range.sha256;
        this.#diagnostics?.check(`${kind}Md5Match`, match);
        read.fill(0);
        requireSafe(match, "RESTORE_METADATA_VERIFY");
      }
      return { status: "VERIFIED_BOOT_PENDING", fullFlashMd5Match: true, metadataMatch: true, resetIssued: false };
    } finally {
      image.fill(0);
    }
  }
  #clearRecovery() {
    this.#recoveryImage?.fill(0);
    this.#recoveryImage = void 0;
    this.#recoveryManifest = void 0;
    this.#recoveryHandle = void 0;
  }
  async writeImage(offset, image, { mode, slotOffset, progress = () => {
  }, onErase = () => {
  }, onVerify = () => {
  } } = {}) {
    if (mode === "fresh") return this.#writeFirstImage(offset, image, progress, onErase, onVerify);
    const data = image.slice();
    this.#range(offset, data.length);
    requireSafe(this.#writesAllowed, "DEVICE_WRITES_LOCKED");
    requireSafe(!this.#candidate || this.#candidateMode === "update" && offset === 65536 && slotOffset === 65536, "UNQUALIFIED_SLOT");
    requireSafe(!this.#writeUsed && mode === "update" && [65536, 4259840].includes(offset) && slotOffset === offset, "RANGE");
    this.#writeUsed = true;
    requireSafe(data.length === PINS.files["app.bin"].bytes && await sha256(data) === PINS.files["app.bin"].sha256, "ASSET");
    requireSafe(Math.ceil(data.length / 4096) * 4096 <= PINS.slotCapacity, "CAPACITY");
    const blocks = Math.ceil(data.length / 1024);
    onErase();
    await this.#command(OP.FLASH_BEGIN, le32(data.length, blocks, 1024, offset, 0), { timeout: 12e4 });
    for (let sequence = 0; sequence < blocks; sequence++) {
      const block = new Uint8Array(1024).fill(255);
      block.set(data.subarray(sequence * 1024, Math.min(data.length, (sequence + 1) * 1024)));
      const checksum = block.reduce((sum, byte) => sum ^ byte, 239);
      await this.#command(OP.FLASH_DATA, concat(le32(1024, sequence, 0, 0), block), { checksum });
      if (sequence % 32 === 0 || sequence === blocks - 1) progress(Math.min(1, (sequence + 1) / blocks), { confirmedBytes: Math.min(data.length, (sequence + 1) * 1024), totalBytes: data.length });
    }
  }
  async eraseAll({ source, cleanInstall = false, automaticInstall = false, expectedOriginalMd5, expectedMac, backupConfirmed, tfRemoved, planConfirmed, eraseConfirmed, protection } = {}) {
    this.#range(0, PINS.flashBytes);
    requireSafe(this.#firstAllowed && !this.#writesAllowed, "FRESH_DEVICE_PENDING");
    requireSafe(!this.#candidate || this.#candidateMode === "fresh" && (this.#cleanInstall ? cleanInstall && cleanStateAllowed(source) : source === "waveshare-factory-20260120"), "UNKNOWN");
    requireSafe(!automaticInstall || this.#automaticInstall && this.#candidate && this.#cleanInstall && protection === void 0, "BUILD_SCOPE");
    requireSafe(automaticInstall || tfRemoved === true && planConfirmed === true, "BACKUP");
    if (protection !== void 0) {
      requireSafe(this.#candidate, "BUILD_SCOPE");
      savedProtection(protection, { mode: "fresh", mac: normalizeMac(expectedMac) });
    } else requireSafe(automaticInstall || backupConfirmed === true, "BACKUP");
    requireSafe(eraseConfirmed === true, "ERASE_CONFIRM");
    requireSafe(this.#firstStage === "IDLE" && !this.#writeUsed, "STATE");
    this.#firstStage = "RESERVED";
    this.#writeUsed = true;
    try {
      const info = await this.identity();
      requireSafe(normalizeMac(info.mac) === normalizeMac(expectedMac), "IDENTITY");
      if (this.#cleanInstall) {
        requireSafe(expectedOriginalMd5 === this.#grantedBackupMd5 && await this.flashMd5(0, PINS.flashBytes) === this.#grantedBackupMd5, "BACKUP_STALE");
      } else await verifyInitialFlash(this, source);
      await this.#command(OP.FLASH_BEGIN, le32(PINS.flashBytes, PINS.flashBytes / 1024, 1024, 0, 0), { timeout: 48e4 });
      requireSafe(await this.flashMd5(0, PINS.flashBytes) === PINS.blankFlashMd5, "ERASE_VERIFY");
      this.#firstStage = "ERASED_VERIFIED";
    } catch (error) {
      this.#fatal = true;
      throw error;
    }
  }
  async #writeFirstImage(offset, image, progress, onErase, onVerify) {
    this.#range(offset, image.length);
    requireSafe(this.#firstAllowed && !this.#writesAllowed, "FRESH_DEVICE_PENDING");
    requireSafe(this.#firstStage === "ERASED_VERIFIED" && this.#firstNext < FIRST_FILES.length, "STATE");
    this.#firstStage = "WRITING";
    try {
      const name = FIRST_FILES[this.#firstNext], pin = PINS.files[name], data = image.slice();
      requireSafe(offset === pin.offset && data.length === pin.bytes && await sha256(data) === pin.sha256, "ASSET");
      const blocks = Math.ceil(data.length / 1024), end = offset + Math.ceil(data.length / 4096) * 4096;
      requireSafe(end <= (this.#firstNext + 1 < FIRST_FILES.length ? PINS.files[FIRST_FILES[this.#firstNext + 1]].offset : 4259840), "RANGE");
      onErase();
      await this.#command(OP.FLASH_BEGIN, le32(data.length, blocks, 1024, offset, 0), { timeout: 12e4 });
      for (let sequence = 0; sequence < blocks; sequence++) {
        const block = new Uint8Array(1024).fill(255);
        block.set(data.subarray(sequence * 1024, (sequence + 1) * 1024));
        await this.#command(OP.FLASH_DATA, concat(le32(1024, sequence, 0, 0), block), { checksum: block.reduce((sum, b) => sum ^ b, 239) });
        if (sequence % 32 === 0 || sequence === blocks - 1) progress((this.#firstNext + (sequence + 1) / blocks) / FIRST_FILES.length, { confirmedBytes: Math.min(data.length, (sequence + 1) * 1024), totalBytes: data.length });
      }
      onVerify();
      requireSafe(await this.flashMd5(offset, data.length) === pin.md5, "VERIFY");
      this.#firstNext++;
      this.#firstStage = this.#firstNext === FIRST_FILES.length ? "COMPLETE" : "ERASED_VERIFIED";
    } catch (error) {
      this.#fatal = true;
      throw error;
    }
  }
  cancel() {
    this.#fatal = true;
    this.#clearRecovery();
    this.#wire.cancel();
  }
  async disconnect() {
    this.#fatal = true;
    this.#clearRecovery();
    await this.#wire.disconnect();
  }
};

// node_modules/esptool-js/lib/types/error.js
var ESPError = class extends Error {
  constructor(message) {
    super(message);
    this.name = new.target.name;
    Object.setPrototypeOf(this, new.target.prototype);
  }
};

// node_modules/esptool-js/lib/util.js
function sleep(ms) {
  return new Promise((resolve) => setTimeout(resolve, ms));
}

// node_modules/esptool-js/lib/webserial.js
var Transport = class {
  constructor(device, tracing = false, enableSlipReader = true) {
    this.device = device;
    this.tracing = tracing;
    this.slipReaderEnabled = false;
    this.baudrate = 0;
    this.traceLog = "";
    this.lastTraceTime = Date.now();
    this.buffer = new Uint8Array(0);
    this.onDeviceLostCallback = null;
    this.SLIP_END = 192;
    this.SLIP_ESC = 219;
    this.SLIP_ESC_END = 220;
    this.SLIP_ESC_ESC = 221;
    this._DTR_state = false;
    this.slipReaderEnabled = enableSlipReader;
  }
  /**
   * Set callback for when device is lost
   * @param {Function} callback Function to call when device is lost
   */
  setDeviceLostCallback(callback) {
    this.onDeviceLostCallback = callback;
  }
  /**
   * Update the device reference (used when re-selecting device after reset)
   * @param {typeof import("w3c-web-serial").SerialPort} newDevice New SerialPort device
   */
  updateDevice(newDevice) {
    this.device = newDevice;
    this.trace("Device reference updated");
  }
  /**
   * Request the serial device vendor ID and Product ID as string.
   * @returns {string} Return the device VendorID and ProductID from SerialPortInfo as formatted string.
   */
  getInfo() {
    const info = this.device.getInfo();
    return info.usbVendorId && info.usbProductId ? `WebSerial VendorID 0x${info.usbVendorId.toString(16)} ProductID 0x${info.usbProductId.toString(16)}` : "";
  }
  /**
   * Request the serial device vendor id from SerialPortInfo.
   * @returns {number | undefined} Return the vendor ID.
   */
  getVid() {
    return this.device.getInfo().usbVendorId;
  }
  /**
   * Request the serial device product id from SerialPortInfo.
   * @returns {number | undefined} Return the product ID.
   */
  getPid() {
    return this.device.getInfo().usbProductId;
  }
  /**
   * Format received or sent data for tracing output.
   * @param {string} message Message to format as trace line.
   */
  trace(message) {
    const delta = Date.now() - this.lastTraceTime;
    const prefix = `TRACE ${delta.toFixed(3)}`;
    const traceMessage = `${prefix} ${message}`;
    console.log(traceMessage);
    this.traceLog += traceMessage + "\n";
  }
  async returnTrace() {
    try {
      await navigator.clipboard.writeText(this.traceLog);
      console.log("Text copied to clipboard!");
    } catch (err) {
      console.error("Failed to copy text:", err);
    }
  }
  hexify(s) {
    return Array.from(s).map((byte) => byte.toString(16).padStart(2, "0")).join("").padEnd(16, " ");
  }
  hexConvert(uint8Array, autoSplit = true) {
    if (autoSplit && uint8Array.length > 16) {
      let result = "";
      let s = uint8Array;
      while (s.length > 0) {
        const line = s.slice(0, 16);
        const asciiLine = String.fromCharCode(...line).split("").map((c) => c === " " || c >= " " && c <= "~" && c !== "  " ? c : ".").join("");
        s = s.slice(16);
        result += `
    ${this.hexify(line.slice(0, 8))} ${this.hexify(line.slice(8))} | ${asciiLine}`;
      }
      return result;
    } else {
      return this.hexify(uint8Array);
    }
  }
  /**
   * Format data packet using the Serial Line Internet Protocol (SLIP).
   * @param {Uint8Array} data Binary unsigned 8 bit array data to format.
   * @returns {Uint8Array} Formatted unsigned 8 bit data array.
   */
  slipWriter(data) {
    const outData = [];
    outData.push(192);
    for (let i = 0; i < data.length; i++) {
      if (data[i] === 219) {
        outData.push(219, 221);
      } else if (data[i] === 192) {
        outData.push(219, 220);
      } else {
        outData.push(data[i]);
      }
    }
    outData.push(192);
    return new Uint8Array(outData);
  }
  /**
   * Write binary data to device using the WebSerial device writable stream.
   * @param {Uint8Array} data 8 bit unsigned data array to write to device.
   */
  async write(data) {
    const outData = this.slipWriter(data);
    if (this.device.writable) {
      const writer = this.device.writable.getWriter();
      if (this.tracing) {
        this.trace(`Write ${outData.length} bytes: ${this.hexConvert(outData)}`);
      }
      await writer.write(outData);
      writer.releaseLock();
    }
  }
  /**
   * Append a buffer array after another buffer array
   * @param {Uint8Array} arr1 - First array buffer.
   * @param {Uint8Array} arr2 - magic hex number to select ROM.
   * @returns {Uint8Array} Return a 8 bit unsigned array.
   */
  appendArray(arr1, arr2) {
    const combined = new Uint8Array(arr1.length + arr2.length);
    combined.set(arr1);
    combined.set(arr2, arr1.length);
    return combined;
  }
  /**
   * Read from serial device and append to buffer
   */
  async readLoop() {
    var _a;
    while (this.device.readable) {
      this.reader = (_a = this.device.readable) === null || _a === void 0 ? void 0 : _a.getReader();
      try {
        const { value, done } = await this.reader.read();
        if (done) {
          this.trace(`Serial port done`);
          break;
        }
        if (value && value.length) {
          const newValue = Uint8Array.from(value);
          this.buffer = this.appendArray(this.buffer, newValue);
        }
      } catch (error) {
        if (error instanceof Error) {
          const nonFatal = ["BufferOverrunError", "FramingError", "BreakError", "ParityError"];
          if (nonFatal.includes(error.name)) {
            this.trace(`Recoverable serial port error: ${error.message}`);
            continue;
          }
          this.trace(`Unrecoverable serial port error: ${error.message}`);
          break;
        }
        if (error instanceof DOMException) {
          if (this.onDeviceLostCallback) {
            this.onDeviceLostCallback();
          } else {
            this.trace(`Unrecoverable serial port error: ${error.message}`);
          }
          break;
        }
        this.trace(`Unrecoverable serial port error: ${error}`);
        break;
      } finally {
        this.reader.releaseLock();
      }
    }
    this.trace(`readLoop exited`);
  }
  flushInput() {
    this.buffer = new Uint8Array(0);
  }
  /**
   * Actively drain the input buffer: wait for in-flight bytes to arrive
   * (the ROM repeats an unsupported command response 8 times) and discard them.
   * Flushing alone only drops the bytes already buffered.
   * @param {number} quietMs Time without new bytes before considering the stream drained
   * @param {number} maxMs Upper bound on the total wait
   */
  async drainInput(quietMs = 100, maxMs = 400) {
    const deadline = Date.now() + maxMs;
    let lastLength = -1;
    while (Date.now() < deadline && this.buffer.length !== lastLength) {
      lastLength = this.buffer.length;
      await sleep(quietMs);
    }
    if (this.tracing) {
      this.trace(`Drained ${this.buffer.length} bytes from serial buffer`);
    }
    this.flushInput();
  }
  async flushOutput() {
    try {
      if (this.device.writable) {
        const writer = this.device.writable.getWriter();
        await writer.close();
        writer.releaseLock();
      }
    } catch (error) {
      this.trace(`Error while flushing output: ${error}`);
    }
  }
  // `inWaiting` returns the count of bytes in the buffer
  inWaiting() {
    return this.buffer.length;
  }
  // peek at the buffer without removing the data from the buffer
  peek() {
    return this.buffer;
  }
  /**
   * Detect if the data read from device is a Fatal or Guru meditation error.
   * @param {Uint8Array} input Data read from device
   */
  detectPanicHandler(input) {
    const guruMeditationRegex = /G?uru Meditation Error: (?:Core \d panic'ed \(([a-zA-Z ]*)\))?/;
    const fatalExceptionRegex = /F?atal exception \(\d+\): (?:([a-zA-Z ]*)?.*epc)?/;
    const inputString = new TextDecoder("utf-8").decode(input);
    const match = inputString.match(guruMeditationRegex) || inputString.match(fatalExceptionRegex);
    if (match) {
      const cause = match[1] || match[2];
      const msg = `Guru Meditation Error detected${cause ? ` (${cause})` : ""}`;
      throw new Error(msg);
    }
  }
  /**
   * Take a data array and return the first well formed packet after
   * replacing the escape sequence. Reads at least 8 bytes.
   * @param {number} timeout Timeout read data.
   * @returns {Uint8Array} Formatted packet using SLIP escape sequences.
   */
  async read(timeout) {
    let partialPacket = null;
    let isEscaping = false;
    let readBytes = null;
    while (true) {
      const timeStamp = Date.now();
      readBytes = new Uint8Array(0);
      while (Date.now() - timeStamp < timeout) {
        if (this.buffer.length > 0) {
          readBytes = this.buffer;
          this.buffer = new Uint8Array(0);
          break;
        } else {
          await sleep(1);
        }
      }
      if (!readBytes || readBytes.length === 0) {
        const msg = partialPacket === null ? "Serial data stream stopped: Possible serial noise or corruption." : "No serial data received.";
        if (this.tracing) {
          this.trace(msg);
        }
        throw new ESPError(msg);
      }
      if (this.tracing) {
        this.trace(`Read ${readBytes.length} bytes: ${this.hexConvert(readBytes)}`);
      }
      for (let i = 0; i < readBytes.length; i++) {
        const byte = readBytes[i];
        if (partialPacket === null) {
          if (byte === this.SLIP_END) {
            partialPacket = new Uint8Array(0);
          } else {
            if (this.tracing) {
              this.trace(`Read invalid data: ${this.hexConvert(readBytes)}`);
            }
            const remainingData = this.buffer;
            if (this.tracing) {
              this.trace(`Remaining data in serial buffer: ${this.hexConvert(remainingData)}`);
            }
            this.detectPanicHandler(new Uint8Array([...readBytes, ...remainingData || []]));
            throw new ESPError(`Invalid head of packet (0x${byte.toString(16)}): Possible serial noise or corruption.`);
          }
        } else if (isEscaping) {
          isEscaping = false;
          if (byte === this.SLIP_ESC_END) {
            partialPacket = this.appendArray(partialPacket, new Uint8Array([this.SLIP_END]));
          } else if (byte === this.SLIP_ESC_ESC) {
            partialPacket = this.appendArray(partialPacket, new Uint8Array([this.SLIP_ESC]));
          } else {
            if (this.tracing) {
              this.trace(`Read invalid data: ${this.hexConvert(readBytes)}`);
            }
            const remainingData = this.buffer;
            if (this.tracing) {
              this.trace(`Remaining data in serial buffer: ${this.hexConvert(remainingData)}`);
            }
            this.detectPanicHandler(new Uint8Array([...readBytes, ...remainingData || []]));
            throw new ESPError(`Invalid SLIP escape (0xdb, 0x${byte.toString(16)})`);
          }
        } else if (byte === this.SLIP_ESC) {
          isEscaping = true;
        } else if (byte === this.SLIP_END) {
          if (this.tracing) {
            this.trace(`Received full packet: ${this.hexConvert(partialPacket)}`);
          }
          if (i + 1 < readBytes.length) {
            const remainingBytes = readBytes.slice(i + 1);
            this.buffer = this.appendArray(remainingBytes, this.buffer);
          }
          return partialPacket;
        } else {
          partialPacket = this.appendArray(partialPacket, new Uint8Array([byte]));
        }
      }
    }
  }
  /**
   * Read from serial device without SLIP formatting. Calls onData for each chunk.
   * Stops when isClosed() returns true, the stream ends/errors, or disconnect() is called.
   *
   * The reader is stored on the instance so that disconnect() can cancel a pending
   * read: isClosed() is only evaluated after each chunk arrives, so on an idle
   * device a function-local reader would keep the stream locked forever and make
   * disconnect() block in waitForUnlock().
   * @param {Function} onData Callback for each chunk of data read
   * @param {Function} isClosed Function that returns true when reading should stop (e.g. when console is closed)
   */
  async rawRead(onData, isClosed) {
    let reader;
    try {
      if (!this.device.readable) {
        return;
      }
      reader = this.device.readable.getReader();
      this.reader = reader;
      while (!isClosed()) {
        const { value, done } = await reader.read();
        if (done || !value)
          break;
        if (this.tracing) {
          this.trace(`Read ${value.length} bytes: ${this.hexConvert(value)}`);
        }
        onData(value);
      }
    } catch (error) {
      this.trace(`Error reading from serial port: ${error}`);
      if (error instanceof Error && error.name === "NetworkError" && error.message.includes("device has been lost")) {
        this.trace("Device lost detected (NetworkError)");
        if (this.onDeviceLostCallback) {
          this.onDeviceLostCallback();
        }
      }
    } finally {
      reader === null || reader === void 0 ? void 0 : reader.releaseLock();
      if (this.reader === reader) {
        this.reader = void 0;
      }
    }
  }
  /**
   * Send the RequestToSend (RTS) signal to given state
   * # True for EN=LOW, chip in reset and False EN=HIGH, chip out of reset
   * @param {boolean} state Boolean state to set the signal
   */
  async setRTS(state) {
    await this.device.setSignals({ requestToSend: state });
    await this.setDTR(this._DTR_state);
  }
  /**
   * Send the dataTerminalReady (DTS) signal to given state
   * # True for IO0=LOW, chip in reset and False IO0=HIGH
   * @param {boolean} state Boolean state to set the signal
   */
  async setDTR(state) {
    this._DTR_state = state;
    await this.device.setSignals({ dataTerminalReady: state });
  }
  /**
   * Set the device signals to given states
   * # True for IO0=LOW, chip in reset and False IO0=HIGH
   * @param {boolean} dtr dataTerminalReady (DTS) signal boolean state
   * @param {boolean} rts requestToSend (RTS) signal boolean state
   * @param {boolean} breakSignal break signal boolean state
   */
  async setSignals(dtr, rts, breakSignal) {
    if (dtr) {
      this._DTR_state = dtr;
    }
    await this.device.setSignals({ dataTerminalReady: dtr, requestToSend: rts, break: breakSignal });
  }
  /**
   * Connect to serial device using the Webserial open method.
   * @param {number} baud Number baud rate for serial connection. Default is 115200.
   * @param {typeof import("w3c-web-serial").SerialOptions} serialOptions Serial Options for WebUSB SerialPort class.
   */
  async connect(baud = 115200, serialOptions = {}) {
    await this.device.open({
      baudRate: baud,
      dataBits: serialOptions === null || serialOptions === void 0 ? void 0 : serialOptions.dataBits,
      stopBits: serialOptions === null || serialOptions === void 0 ? void 0 : serialOptions.stopBits,
      bufferSize: serialOptions === null || serialOptions === void 0 ? void 0 : serialOptions.bufferSize,
      parity: serialOptions === null || serialOptions === void 0 ? void 0 : serialOptions.parity,
      flowControl: serialOptions === null || serialOptions === void 0 ? void 0 : serialOptions.flowControl
    });
    this.baudrate = baud;
  }
  /**
   * Change the host-side baud rate, preferring an in-place capability when the
   * serial-port implementation provides one.
   * @param {number} baud New baud rate.
   * @param {SerialOptions} serialOptions Options to preserve when a reopen is required.
   * @returns {boolean} True when the port had to be closed and reopened.
   */
  async changeBaudrate(baud, serialOptions = {}) {
    const configurableDevice = this.device;
    if (typeof configurableDevice.setBaudRate === "function") {
      if (this.tracing) {
        this.trace(`Changing host baud rate to ${baud} in place`);
      }
      await configurableDevice.setBaudRate(baud);
      this.baudrate = baud;
      return false;
    }
    if (this.tracing) {
      this.trace(`Reopening serial port at ${baud} baud`);
    }
    await this.disconnect();
    await sleep(50);
    await this.connect(baud, serialOptions);
    await sleep(50);
    this.readLoop();
    return true;
  }
  /**
   * Wait for a given timeout ms for serial device unlock.
   * @param {number} timeout Timeout time in milliseconds (ms) to sleep
   */
  async waitForUnlock(timeout) {
    while (this.device.readable && this.device.readable.locked || this.device.writable && this.device.writable.locked) {
      await sleep(timeout);
    }
  }
  /**
   * Disconnect from serial device by running SerialPort.close() after streams unlock.
   */
  async disconnect() {
    var _a, _b;
    if ((_a = this.device.readable) === null || _a === void 0 ? void 0 : _a.locked) {
      await ((_b = this.reader) === null || _b === void 0 ? void 0 : _b.cancel());
    }
    await this.waitForUnlock(400);
    await this.device.close();
    this.reader = void 0;
  }
};

// src/serial.js
var StrictSerialTransport = class {
  #port;
  #codec;
  #reader;
  #writer;
  #pendingRead;
  #opened = false;
  #dead = false;
  #bytes = [];
  #inFrame = false;
  #escape = false;
  #packets = [];
  #writeTimeout;
  #closeTimeout;
  #diagnostics;
  constructor(port, { writeTimeout = 1e4, closeTimeout = 2e3, diagnostics } = {}) {
    this.#diagnostics = diagnostics;
    this.#port = port;
    this.#codec = new Transport(port, false);
    this.#writeTimeout = writeTimeout;
    this.#closeTimeout = closeTimeout;
  }
  async #bounded(promise, ms) {
    let timer;
    try {
      return await Promise.race([promise, new Promise((_, reject) => {
        timer = setTimeout(() => reject(new Stop("TIMEOUT")), ms);
      })]);
    } finally {
      clearTimeout(timer);
    }
  }
  async #chunk(ms, quietAllowed = false) {
    if (!this.#pendingRead) this.#pendingRead = this.#reader.read();
    try {
      const chunk = await this.#bounded(this.#pendingRead, ms);
      this.#pendingRead = void 0;
      return chunk;
    } catch (error) {
      if (quietAllowed && error instanceof Stop && error.code === "TIMEOUT") return void 0;
      throw error;
    }
  }
  getInfo() {
    return this.#port.getInfo();
  }
  async connect() {
    requireSafe(!this.#opened && !this.#dead, "STATE");
    try {
      this.#diagnostics?.event("openAttempts");
      await this.#port.open({ baudRate: 115200, dataBits: 8, stopBits: 1, parity: "none", flowControl: "none", bufferSize: 65536 });
      this.#opened = true;
      this.#diagnostics?.event("openSuccess");
      requireSafe(this.#port.readable && this.#port.writable, "IO");
      this.#reader = this.#port.readable.getReader();
      const deadline = Date.now() + 500;
      let discarded = 0;
      while (true) {
        requireSafe(Date.now() < deadline, "PROTOCOL");
        const chunk = await this.#chunk(Math.min(50, deadline - Date.now()), true);
        if (!chunk) break;
        requireSafe(!chunk.done && chunk.value, "DISCONNECTED");
        discarded += chunk.value.length;
        requireSafe(discarded <= 4096, "PROTOCOL");
      }
    } catch {
      if (!this.#opened) this.#diagnostics?.event("openErrors");
      this.#dead = true;
      throw new Stop("CONNECTION");
    }
  }
  async write(packet) {
    requireSafe(this.#opened && !this.#dead && this.#port.writable, "IO");
    const writer = this.#port.writable.getWriter();
    this.#writer = writer;
    try {
      await this.#bounded(writer.write(this.#codec.slipWriter(packet)), this.#writeTimeout);
      requireSafe(!this.#dead, "CANCELLED");
    } catch {
      this.#dead = true;
      writer.abort().catch(() => {
      });
      throw new Stop("IO");
    } finally {
      writer.releaseLock();
      this.#writer = void 0;
    }
  }
  #consume(chunk) {
    requireSafe(chunk instanceof Uint8Array && chunk.length <= 65536, "PROTOCOL");
    for (const value of chunk) {
      if (value === 192) {
        requireSafe(!this.#escape, "PROTOCOL");
        if (this.#inFrame && this.#bytes.length) {
          this.#packets.push(Uint8Array.from(this.#bytes));
          requireSafe(this.#packets.length <= 8, "PROTOCOL");
        }
        this.#inFrame = true;
        this.#bytes = [];
        continue;
      }
      requireSafe(this.#inFrame, "PROTOCOL");
      if (this.#escape) {
        requireSafe(value === 220 || value === 221, "PROTOCOL");
        this.#bytes.push(value === 220 ? 192 : 219);
        this.#escape = false;
      } else if (value === 219) this.#escape = true;
      else this.#bytes.push(value);
      requireSafe(this.#bytes.length <= 512, "PROTOCOL");
    }
  }
  async read(timeout = 1e4) {
    requireSafe(this.#opened && !this.#dead, "IO");
    const deadline = Date.now() + timeout;
    try {
      while (!this.#packets.length) {
        requireSafe(Date.now() < deadline, "TIMEOUT");
        const chunk = await this.#chunk(Math.max(1, deadline - Date.now()));
        requireSafe(!chunk.done && chunk.value, "DISCONNECTED");
        this.#consume(chunk.value);
      }
      return this.#packets.shift();
    } catch (error) {
      this.#dead = true;
      this.#reader?.cancel().catch(() => {
      });
      throw error instanceof Stop ? error : new Stop("IO");
    }
  }
  cancel() {
    this.#diagnostics?.event("cancelRequests");
    this.#dead = true;
    this.#reader?.cancel().catch(() => {
    });
    this.#writer?.abort().catch(() => {
    });
  }
  async disconnect() {
    this.#dead = true;
    try {
      if (this.#reader) {
        await this.#bounded(this.#reader.cancel().catch(() => {
        }), this.#closeTimeout);
        this.#reader.releaseLock();
        this.#reader = void 0;
      }
      if (this.#opened) {
        this.#diagnostics?.event("closeAttempts");
        try {
          await this.#bounded(this.#port.close(), this.#closeTimeout);
          this.#opened = false;
          this.#diagnostics?.event("closeSuccess");
        } catch (error) {
          this.#diagnostics?.event("closeErrors");
          throw error;
        }
      }
      this.#pendingRead = void 0;
      this.#bytes.fill(0);
      this.#bytes = [];
      for (const packet of this.#packets) packet.fill(0);
      this.#packets = [];
      this.#codec = void 0;
      this.#port = void 0;
      this.#diagnostics?.closed(true);
    } catch (error) {
      this.#diagnostics?.closed(false);
      this.#diagnostics?.error(error);
      throw error;
    }
  }
};

// public/tf-download.json
var tf_download_default = {
  url: "https://pan.baidu.com/s/1rKlCPF4qCJf15lzuXRFaZQ?pwd=dkfk",
  code: "dkfk"
};

// src/one-click-main.js
startOneClickUI({
  build: "R15-public-a59e7f5ba33c",
  sourceCommit: "a59e7f5ba33c23cc77c3fe97cd71fadd617e0331",
  tfDownload: tf_download_default,
  requestDriver: async (diagnostics) => {
    const port = await requestSerialPort(navigator.serial, diagnostics);
    return new S3Rom(new StrictSerialTransport(port, { diagnostics }), { candidate: true, diagnostics });
  }
});
//# sourceMappingURL=install-31.js.map
