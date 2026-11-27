//
// Copyright (c) 2026 Dmitry Arkhipov (grisumbras@yandex.ru)
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//
// Official repository: https://github.com/boostorg/json
//

#ifndef BOOST_JSON_BENCH_INSTRUMENTS_HPP
#define BOOST_JSON_BENCH_INSTRUMENTS_HPP

#include <boost/describe/class.hpp>
#include <boost/optional/optional.hpp>
#include <string>
#include <vector>

namespace boost {
namespace json {
namespace instruments {

struct envelope_node
{
    int tick;
    int value;
};
BOOST_DESCRIBE_STRUCT( envelope_node, (), (tick, value) )

struct envelope
{
    std::vector<envelope_node> nodes;
    int loop_end;
    int loop_start;
    int release_node;
    int sustain_end;
    int sustain_start;
};
BOOST_DESCRIBE_STRUCT
(
    envelope,
    (),
    (nodes, loop_end, loop_start, release_node, sustain_end, sustain_start)
)

struct instrument
{
    std::string name;
    std::string legacy_filename;
    envelope panning_envelope;
    envelope pitch_envelope;
    envelope volume_envelope;
    std::nullptr_t note_map;
    std::nullptr_t sample_map;
    std::nullptr_t tuning;
    int default_filter_cutoff;
    int default_filter_mode;
    int default_filter_resonance;
    int default_pan;
    int duplicate_check_type;
    int duplicate_note_action;
    int fadeout;
    int global_volume;
    int graph_insert;
    int midi_bank;
    int midi_channel;
    int midi_drum_set;
    int midi_program;
    int new_note_action;
    int pitch_pan_center;
    int pitch_pan_separation;
    int pitch_to_tempo_lock;
    int random_cutoff_weight;
    int random_pan_weight;
    int random_resonance_weight;
    int random_volume_weight;
    int volume_ramp_down;
    int volume_ramp_up;
    bool default_filter_cutoff_enabled;
    bool default_filter_resonance_enabled;
};
BOOST_DESCRIBE_STRUCT
(
    instrument,
    (),
    ( name,
      legacy_filename,
      panning_envelope,
      pitch_envelope,
      volume_envelope,
      note_map,
      sample_map,
      tuning,
      default_filter_cutoff,
      default_filter_mode,
      default_filter_resonance,
      default_pan,
      duplicate_check_type,
      duplicate_note_action,
      fadeout,
      global_volume,
      graph_insert,
      midi_bank,
      midi_channel,
      midi_drum_set,
      midi_program,
      new_note_action,
      pitch_pan_center,
      pitch_pan_separation,
      pitch_to_tempo_lock,
      random_cutoff_weight,
      random_pan_weight,
      random_resonance_weight,
      random_volume_weight,
      volume_ramp_down,
      volume_ramp_up,
      default_filter_cutoff_enabled,
      default_filter_resonance_enabled )
)

struct pattern_data
{
    int channel;
    int fxcmd;
    int fxparam;
    int instr;
    int note;
    int row;
    int volcmd;
    int volval;
};
BOOST_DESCRIBE_STRUCT
(
    pattern_data,
    (),
    (channel, fxcmd, fxparam, instr, note, row, volcmd, volval)
)

struct pattern
{
    optional<std::vector<pattern_data>> data;
    std::string name;
    int rows;
    int rows_per_beat;
    int rows_per_measure;
};
BOOST_DESCRIBE_STRUCT
(
    pattern, (), (data, name, rows, rows_per_beat, rows_per_measure)
)

struct sample
{
    std::string legacy_filename;
    std::string name;
    int c5_samplerate;
    int global_volume;
    int length;
    int loop_end;
    int loop_start;
    int pan;
    int sustain_end;
    int sustain_start;
    int vibrato_depth;
    int vibrato_rate;
    int vibrato_sweep;
    int vibrato_type;
    int volume;
};
BOOST_DESCRIBE_STRUCT
(
    sample,
    (),
    ( c5_samplerate,
      global_volume,
      legacy_filename,
      length,
      loop_end,
      loop_start,
      name,
      pan,
      sustain_end,
      sustain_start,
      vibrato_depth,
      vibrato_rate,
      vibrato_sweep,
      vibrato_type,
      volume )
)

struct reading
{
   std::vector<instrument> instruments;
   std::vector<pattern> patterns;
   std::vector<sample> samples;
   optional<std::string> message;
   optional<std::vector<std::nullptr_t>> orderlist;
   std::string name;
   std::nullptr_t pluginstate;
   std::nullptr_t graphstate;
   int version;
};
BOOST_DESCRIBE_STRUCT(
    reading,
    (),
    ( instruments,
      patterns,
      samples,
      message,
      orderlist,
      name,
      pluginstate,
      graphstate,
      version )
)

} // namespace instruments

struct instruments_support
{
    using type = instruments::reading;
    static constexpr char const* const name = "instruments.json";
};

} // namespace json
} // namespace boost

#endif // BOOST_JSON_BENCH_INSTRUMENTS_HPP
