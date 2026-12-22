use_bpm 120
p1 = [chord(:E3,"minor7"),
      chord(:C3,"minor7"),
      chord(:D3,"major"),
      chord(:E3,"m11"),
      ]
with_synth :piano do
  live_loop :piano do
    p1.each{
      |c|
      play c, amp: 1.5 , decay: 3.5
      sleep 4
    }
  end
end
sleep 16
# Set this to a local WAV path to replace the built-in sample.
sample_path = nil
sample(sample_path || :ambi_choir, pitch: 2, rate: 1, amp: 2)
