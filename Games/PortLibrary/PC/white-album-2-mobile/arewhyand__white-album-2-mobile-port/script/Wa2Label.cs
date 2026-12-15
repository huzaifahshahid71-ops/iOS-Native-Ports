// using FFmpeg.AutoGen;
using Godot;
using System;
using System.Collections.Generic;
using System.Linq;
public class TextParseResult
{
	public Vector2 EndPosition = Vector2.Zero;
	public bool ParseEnd = false;
	public bool WaitKey = false;
	public bool ShortContinuation;
}
public class TextTag
{
	public int Type;
	public int Value;
}
public class CharRenderData
{
	public int X;
	public int Y;
	public int Size;
	public float Alpha = 1.0f;
	public char Chr;
	public bool IsRuby;
	public CharRenderData(char ch, int drawX, int drawY, int size, int v)
	{
		X = drawX;
		Y = drawY;
		Chr = ch;
		Size = size;
		if (v >= 0 && v < 16)
		{
			Alpha = Mathf.Pow(2, v - 16);
		}
		else if (v < 0)
		{
			Alpha = 0.0f;
		}
	}
}
[GlobalClass]
public partial class Wa2Label : Node2D
{
	[Export]
	public Color Color = new Color(1.0f, 1.0f, 1.0f, 1.0f);
	[Export]
	public string Text;
	[Export]
	public Texture2D FontTexture;
	[Export]
	public Texture2D ShadowTexture;
	[Export]
	public bool Shadow = true;
	[Export]
	public int FontSize = 28;
	[Export]
	public int Rect1Size = 40;
	// [Export]
	// public int Rect2Size = 31;
	[Export]
	public int ParagraphSpacing = 13;
	[Export]
	public int LineSpacing = 0;
	[Export]
	public int MaxLines = 4;
	[Export]
	public int MaxChars = 28;
	// Optional presentation width for responsive readers. Zero retains the
	// original script/layout character grid; this never changes reveal progress.
	public int PixelWidth;
	public bool ReflowPageProse;
	internal int FirstLineIndent;
	// [Export]
	// public string EllipsisChar = "…";
	[Export]
	public Color ShadowColor = new Color(0, 0, 0, 0.9f); // 阴影颜色
														 // [Export]
														 // public int ShadowSize = 8; // 阴影大小

	public int Segment = 0;
	// Optional page start for the mobile reader's presentation copies.
	internal int FirstPresentationSegment;
	// Supplementary captions are literal text, not script formatting commands.
	public bool PlainText;
	public int ProgressStep = 0;
	public bool EnglishLayout => Wa2GameData.Current?.Language == "en";
	public Rect2 TextBounds { get; private set; }
	// The native reader consumes the same parsed/revealed glyphs as the game,
	// so waits, punctuation and formatting commands are never parsed twice.
	public string VisiblePlainText { get; private set; } = "";
	public float[] VisibleGlyphAlpha { get; private set; } = Array.Empty<float>();
	private List<CharRenderData> _renderDatas = new();
	internal int GlyphAtOrBelow(float y)
	{
		int last = -1;
		for (int index = 0; index < _renderDatas.Count; index++)
		{
			var glyph = _renderDatas[index];
			if (glyph.IsRuby || glyph.Alpha <= 0 || char.IsWhiteSpace(glyph.Chr)) continue;
			last = index;
			if (glyph.Y >= y - .5f) return index;
		}
		return last;
	}
	internal float GlyphLineOffset(int index) => index >= 0 && index < _renderDatas.Count ? _renderDatas[index].Y : 0;
	internal readonly record struct ScrollAnchor(int Glyph, float Offset);
	internal ScrollAnchor CaptureScrollAnchor(float top)
	{
		int glyph=GlyphAtOrBelow(top);
		return new ScrollAnchor(glyph,top-GlyphLineOffset(glyph));
	}
	internal float ResolveScrollAnchor(ScrollAnchor anchor) => GlyphLineOffset(anchor.Glyph)+anchor.Offset;
	public override void _Ready()
	{
		if (Wa2EngineMain.Engine.Lang == Wa2EngineMain.Language.JP)
		{
			
			FontTexture = ResourceLoader.Load<Texture2D>("res://assets/fonts/jp/本体80.png");
			ShadowTexture = ResourceLoader.Load<Texture2D>("res://assets/fonts/jp/袋影80.png");
		}
		else
		{
			FontTexture = ResourceLoader.Load<Texture2D>("res://assets/fonts/cn/本体80.png");
			ShadowTexture = ResourceLoader.Load<Texture2D>("res://assets/fonts/cn/袋影80.png");
		}
	}

	public override void _Draw()
	{
		// Two passes keep consecutive draws on one texture so the canvas
		// renderer can batch them instead of alternating shadow/font atlases.
		if (Shadow)
		{
			foreach (CharRenderData r in _renderDatas)
			{
				DrawChar(r, true);
			}
		}
		foreach (CharRenderData r in _renderDatas)
		{
			DrawChar(r, false);
		}
	}
	// public override void _PhysicsProcess(double delta)
	// {

	// }
	public void Clear()
	{
		_renderDatas.Clear();
		TextBounds = new Rect2();
		VisiblePlainText = "";
		VisibleGlyphAlpha = Array.Empty<float>();
		_memoValid = false;
	}
	// Dialogue waiting for a click calls Update every frame with unchanged
	// inputs; reuse the previous layout instead of re-parsing and redrawing.
	private bool _memoValid;
	private string _memoText;
	private int _memoProgress, _memoSegment, _memoFirstSegment, _memoFontSize, _memoMaxChars, _memoPixelWidth, _memoLineSpacing, _memoParagraphSpacing, _memoIndent;
	private Color _memoColor;
	private Color _memoShadowColor;
	private Texture2D _memoFontTexture,_memoShadowTexture;
	private int _memoCellSize;
	private bool _memoShadow;
	private bool _memoPlainText,_memoReflowPageProse;
	private TextParseResult _memoResult;
	private static readonly HashSet<char> ReportedMissing = new();
	public TextParseResult Update(int progress)
	{
		if (_memoValid && ReferenceEquals(_memoText, Text) && _memoProgress == progress && _memoSegment == Segment && _memoFirstSegment == FirstPresentationSegment &&
			_memoFontSize == FontSize && _memoMaxChars == MaxChars && _memoPixelWidth == PixelWidth && _memoLineSpacing == LineSpacing &&
			_memoParagraphSpacing == ParagraphSpacing && _memoIndent==FirstLineIndent && _memoColor == Color && _memoShadow == Shadow &&
			_memoShadowColor == ShadowColor && _memoFontTexture == FontTexture && _memoShadowTexture == ShadowTexture && _memoCellSize == Rect1Size &&
			_memoPlainText == PlainText && _memoReflowPageProse == ReflowPageProse)
		{
			return new TextParseResult { EndPosition = _memoResult.EndPosition, ParseEnd = _memoResult.ParseEnd, WaitKey = _memoResult.WaitKey, ShortContinuation = _memoResult.ShortContinuation };
		}
		TextParseResult parsed = Parse(progress);
		_memoValid = true;
		_memoText = Text;
		_memoPlainText = PlainText;
		_memoReflowPageProse = ReflowPageProse;
		_memoProgress = progress;
		_memoSegment = Segment;
		_memoFirstSegment = FirstPresentationSegment;
		_memoFontSize = FontSize;
		_memoMaxChars = MaxChars;
		_memoPixelWidth = PixelWidth;
		_memoLineSpacing = LineSpacing;
		_memoParagraphSpacing = ParagraphSpacing;
		_memoIndent = FirstLineIndent;
		_memoColor = Color;
		_memoShadow = Shadow;
		_memoShadowColor=ShadowColor;_memoFontTexture=FontTexture;_memoShadowTexture=ShadowTexture;_memoCellSize=Rect1Size;
		_memoResult = new TextParseResult { EndPosition = parsed.EndPosition, ParseEnd = parsed.ParseEnd, WaitKey = parsed.WaitKey, ShortContinuation = parsed.ShortContinuation };
		QueueRedraw();
		return parsed;
	}
	private TextParseResult Parse(int progress)
	{
		//遍历所有字符
		_renderDatas.Clear();
		int Speed = 10;
		int curprogress = 0;
		int waitprogress = 0;
		int curSegment = 0;
		int modFontSize = FontSize;
		Stack<TextTag> tagList = new();
		int drawX = FirstLineIndent;
		int drawY = 0;
		int lastDrawX = 0;
		bool joinedLine = false;
		var explicitBreaks = new HashSet<int>();
		TextParseResult r = new();
		bool english = EnglishLayout;
		int width = PixelWidth>0 ? PixelWidth : MaxChars * (FontSize + LineSpacing);
		Text ??= "";
		// int drawX = 0;
		// int drawY = 0;
		for (int i = 0; i < Text.Length; i++)
		{
			char renderChar = Text[i];
			//当前进度超过目标进度时
			if (r.WaitKey)
			{
				break;
			}
			if (curprogress >= progress && progress != -1)
			{
				if (curSegment >= Segment)
				{
					// r.ParseEnd = true;

					break;
				}
			}
			if (waitprogress > 0)
			{
				curprogress += waitprogress;
				waitprogress = 0;
			}
			switch (PlainText && Text[i] is not ('\n' or '\r') ? '\uffff' : Text[i])
			{
				case (char)0:
					break;
				case (char)0xa:
					if(PlainText){explicitBreaks.Add(_renderDatas.Count);lastDrawX=drawX;drawY+=FontSize+ParagraphSpacing;drawX=0;}
					break;
				case (char)0xd:
					if(!PlainText)goto default;
					break;
				case '<':
					if (i + 1 >= Text.Length) break;
					if (tagList.Count < 15)
					{
						TextTag tag = new();
						switch (Text[++i])
						{
							case 'A':
							case 'a':
								tag.Type = 6;
								tagList.Push(tag);
								break;
							case 'B':
							case 'b':
								tag.Type = 2;
								tagList.Push(tag);
								break;
							case 'C':
							case 'c':
								tag.Type = 1;
								tagList.Push(tag);
								break;
							case 'D':
							case 'd':
								tag.Type = 0;
								tagList.Push(tag);
								break;
							case 'E':
							case 'G':
							case 'H':
							case 'I':
							case 'J':
							case 'L':
							case 'M':
							case 'N':
							case 'O':
							case 'P':
							case 'Q':
							case 'T':
							case 'U':
							case 'V':
							case 'X':
							case 'Y':
							case 'Z':
							case '[':
							case '\\':
							case ']':
							case '^':
							case '_':
							case '`':
							case 'e':
							case 'g':
							case 'h':
							case 'i':
							case 'j':
							case 'l':
							case 'm':
							case 'n':
							case 'o':
							case 'p':
							case 'q':
							case 't':
							case 'u':
							case 'v':
								break;
							case 'F':
							case 'f':
								tag.Type = 4;
								tag.Value = modFontSize;
								i++;
								modFontSize = ParseDecimalDigits(Text, ref i);
								tagList.Push(tag);
								break;
							case 'K':
							case 'k':
								tag.Type = 3;
								tagList.Push(tag);
								break;
							case 'R':
							case 'r':
								//记录当前绘制的位置方便下次遇到|符号时绘制注音字符
								tag.Type = 5;
								tag.Value = drawX;
								tagList.Push(tag);
								break;
							case 'S':
							case 's':
								tag.Type = 7;
								tag.Value = Speed;
								i++;
								switch (ParseDecimalDigits(Text, ref i))
								{
									case 0:
										Speed = 100;
										break;
									case 1:
										Speed = 80;
										break;
									case 2:
										Speed = 60;
										break;
									case 3:
										Speed = 40;
										break;
									case 4:
										Speed = 20;
										break;
									case 5:
										Speed = 10;
										break;
									case 6:
										Speed = 6;
										break;
									case 7:
										Speed = 4;
										break;
									case 8:
										Speed = 2;
										break;
									case 9:
										Speed = 1;
										break;
									case 10:
										Speed = 0;
										break;
								}
								break;
							case 'W':
							case 'w':
								tag.Type = 8;
								i++;
								waitprogress = ParseDecimalDigits(Text, ref i);
								tagList.Push(tag);
								break;
						}
					}
					break;
				case '>':
					if (tagList.Count > 0)
					{
						TextTag tag = tagList.Pop();
						switch (tag.Type)
						{
							case 1:
							case 2:
								break;
							case 3:
							case 5:
								break;
							case 4:
								modFontSize = tag.Value;
								if(english && Wa2EnglishText.NeedsSpaceAtSizeTagSeam(Text,i))
								{
									joinedLine=true;
									explicitBreaks.Add(_renderDatas.Count);
								}
								break;
							case 6:
								break;
							case 7:
								Speed = tag.Value;
								break;
						}
					}
					break;
				case '\\':
					if (i + 1 >= Text.Length) break;
					switch (Text[++i])
					{
						case '<':
						case '>':
						case '\\':
						case '^':
						case '|':
						case '~':
							if (english) { renderChar = Text[i]; goto RenderCharacter; }
							break;
						case '=':
						case '?':
						case '@':
						case 'A':
						case 'B':
						case 'C':
						case 'D':
						case 'E':
						case 'F':
						case 'G':
						case 'H':
						case 'I':
						case 'J':
						case 'K':
						case 'L':
						case 'M':
						case 'N':
						case 'O':
						case 'P':
						case 'Q':
						case 'R':
						case 'S':
						case 'T':
						case 'U':
						case 'V':
						case 'W':
						case 'X':
						case 'Y':
						case 'Z':
						case '[':
						case ']':
						case '_':
						case '`':
						case 'a':
						case 'b':
						case 'c':
						case 'd':
						case 'e':
						case 'f':
						case 'g':
						case 'h':
						case 'i':
						case 'j':
						case 'l':
						case 'm':
						case 'o':
						case 'p':
						case 'q':
						case 'r':
						case 's':
						case 't':
						case 'u':
						case 'v':
						case 'w':
						case 'x':
						case 'y':
						case 'z':
						case '{':
						case '}':
							break;
						case 'k':
							if (curSegment >= Segment && Segment != -1)
							{
								// if (progress != -1)
								// {
								r.WaitKey = true;
								r.ShortContinuation = english && IsDesktopPageContinuation(Text,i);
								// }

								// break;
								// r.ParseEnd = true;
							}
							curSegment++;
							break;
						case 'n':
							if (curSegment < FirstPresentationSegment) break;
							// A PC-width prose wrap is a presentation hint on
							// a full page. Keep its logical space for English
							// without consuming a typewriter step.
							joinedLine = ReflowPageProse && IsProseWrap(Text,i,english);
							if (joinedLine && !english) break;
							explicitBreaks.Add(_renderDatas.Count);
							if (joinedLine) break;
							lastDrawX = drawX;
							if (drawX > 0)
							{
								drawY += FontSize + ParagraphSpacing;
								drawX = 0;
							}

							break;
					}
					break;
				case '^':
					if (english) { renderChar = ' '; goto RenderCharacter; }
					break;
				case '`':
					if (english) { renderChar = '\''; goto RenderCharacter; }
					break;
				case '|':
					//标签类型为5时绘制注音字符
					if (tagList.Count > 0 && tagList.Peek().Type == 5)
					{
						int x = tagList.Peek().Value;
						int y = drawY - 13;
						i++;
						while (i < Text.Length && Text[i] != '>')
						{
							if (curSegment < FirstPresentationSegment)
							{
								i++;
								continue;
							}
							if (curSegment >= Segment)
							{
								_renderDatas.Add(new CharRenderData(Text[i], x + (FontSize - FontSize / 2) / 2, y, FontSize / 2, progress - curprogress) { IsRuby = true });

							}
							else
							{
								_renderDatas.Add(new CharRenderData(Text[i], x + (FontSize - FontSize / 2) / 2, y, FontSize / 2, 16) { IsRuby = true });
							}
							x += FontSize + LineSpacing;
							i++;
						}
					}
					break;
				case '~':
					if (english) { renderChar = ','; goto RenderCharacter; }
					break;
				default:
				RenderCharacter:
					if (curSegment < FirstPresentationSegment) break;
					// Keep separators in the reveal stream, but leave overflow
					// spaces on the preceding line. The next word owns the wrap;
					// trailing spaces must not create an empty scrollable line.
					bool wrappedSeparator = false;
					if (english)
					{
						// The PC script can pad a continuation or a message
						// with spaces. Consume their reveal steps, but only
						// draw one separator between words on the full page.
						// A joined entry starts at a nonzero indent that already includes
						// the separator supplied by TryGetReadingContinuation.
						if (ReflowPageProse && char.IsWhiteSpace(renderChar) &&
						    (drawX==0 || _renderDatas.Count==0 || char.IsWhiteSpace(_renderDatas[^1].Chr)))
						{
							if(curSegment>=Segment)curprogress+=Speed/10;
							joinedLine=false;
							break;
						}
						int advance = Wa2EnglishText.Advance(renderChar, modFontSize, LineSpacing);
						wrappedSeparator = PixelWidth > 0 && char.IsWhiteSpace(renderChar) && drawX > 0 && drawX + advance > width;
						if (joinedLine && drawX > 0 && !char.IsWhiteSpace(renderChar) &&
						    _renderDatas.Count>0 && !char.IsWhiteSpace(_renderDatas[^1].Chr))
							drawX += Wa2EnglishText.Advance(' ',modFontSize,LineSpacing);
						bool wordStart = joinedLine || _renderDatas.Count==0 || i == 0 || char.IsWhiteSpace(Text[i - 1]) || Text[i - 1] == '^';
						int wordWidth = wordStart ? Wa2EnglishText.WordWidth(Text, i, modFontSize, LineSpacing) : 0;
						bool keepTail = ReflowPageProse && wordWidth > advance && drawX >= width*2/3 &&
						    WouldOrphanLastWord(Text,i,drawX,wordWidth,width,modFontSize,LineSpacing);
						if (!wrappedSeparator && drawX > 0 &&
						    (drawX + advance > width || wordWidth <= width && (drawX + wordWidth > width || keepTail)))
						{
							drawX = 0;
							drawY += FontSize + ParagraphSpacing;
						}
					}
					else if (ReflowPageProse && drawX > 0)
					{
						int cell = modFontSize + LineSpacing;
						int groupWidth = cell * PageGlyphGroupLength(Text,i);
						if (drawX + cell > width || groupWidth <= width && drawX + groupWidth > width)
						{
							drawX = 0;
							drawY += FontSize + ParagraphSpacing;
						}
					}
					joinedLine = false;
					int glyphX = wrappedSeparator ? Math.Max(0, Math.Min(drawX, width - Wa2EnglishText.Advance(renderChar, modFontSize, LineSpacing))) : drawX;
					if (curSegment >= Segment)
					{
						curprogress += Speed / 10;
						int v = 16;
						if (progress >= 0)
						{
							v = progress - curprogress;
						}
						_renderDatas.Add(new CharRenderData(renderChar, glyphX, drawY, modFontSize, v));
					}
					else
					{
						_renderDatas.Add(new CharRenderData(renderChar, glyphX, drawY, modFontSize, 16));
					}
					lastDrawX = drawX;
					if (english)
					{
						if (!wrappedSeparator) drawX += Wa2EnglishText.Advance(renderChar, modFontSize, LineSpacing);
					}
					else if (!ReflowPageProse && drawX >= ((MaxChars - 1) * (FontSize + LineSpacing)))
					{
						drawY += FontSize + ParagraphSpacing;
						drawX = 0;
					}
					else
					{
						drawX += modFontSize + LineSpacing;
					}
					break;
			}
		}

		if (drawX != 0 || drawY == 0 || drawX > (MaxChars + 1) * (FontSize + LineSpacing))
		{
			r.EndPosition = new Vector2(drawX, drawY);

		}
		else
		{
			r.EndPosition = new Vector2(lastDrawX + FontSize, drawY - FontSize - ParagraphSpacing);

		}

		TextBounds = new Rect2();
		var plain = new System.Text.StringBuilder();
		var alphas = new List<float>();
		int glyphIndex = 0;
		foreach (var glyph in _renderDatas)
		{
			var box = new Rect2(glyph.X, glyph.Y, english ? Wa2EnglishText.Advance(glyph.Chr, glyph.Size, LineSpacing) : glyph.Size, glyph.Size + (english ? 4 : 0));
			TextBounds = TextBounds.Merge(box);
			if (glyph.Alpha > 0 && !glyph.IsRuby)
			{
				if (explicitBreaks.Contains(glyphIndex) && plain.Length > 0 && !char.IsWhiteSpace(plain[^1]) && !char.IsWhiteSpace(glyph.Chr)) { plain.Append(' '); alphas.Add(1f); }
				plain.Append(glyph.Chr);
				alphas.Add(glyph.Alpha);
			}
			glyphIndex++;
		}
		VisiblePlainText = plain.ToString();
		VisibleGlyphAlpha = alphas.ToArray();
		r.ParseEnd = progress == -1 || curprogress <= (progress - 16);
		return r;
	}

	internal bool TryGetReadingContinuation(out Vector2 position)
	{
		for(int i=_renderDatas.Count-1;i>=0;i--)
		{
			var glyph=_renderDatas[i];
			if(glyph.IsRuby || char.IsWhiteSpace(glyph.Chr))continue;
			position=new Vector2(glyph.X+Wa2EnglishText.Advance(glyph.Chr,glyph.Size,LineSpacing)+
				Wa2EnglishText.Advance(' ',FontSize,LineSpacing),glyph.Y);
			return true;
		}
		position=default;
		return false;
	}

	private static bool IsProseWrap(string text,int newlineMarker,bool throughWait=false)
	{
		int before = newlineMarker-2, after = newlineMarker+1;
		// A desktop page can start with a newline immediately after its wait.
		// Reflow that newline independently of whether the wait is kept.
		if(throughWait && before>0 && text[before]=='k' && text[before-1]=='\\')
			before-=2;
		while (before>=0 && text[before] is ' ' or '^' or '\t') before--;
		while (after<text.Length && text[after] is ' ' or '^' or '\t') after++;
		if (before<0 || after>=text.Length || before>0 && text[before-1]=='\\') return false;
		// Preserve explicit paragraphs, quotation boundaries and formatting.
		return !".!?。！？…‥“”\"」』>\r\n".Contains(text[before]) &&
		       !"\\<\"“「『\r\n".Contains(text[after]);
	}

	private static bool IsDesktopPageContinuation(string text,int waitMarker)
	{
		// The reader must also confirm that the original message has no wait.
		int start=waitMarker+3;
		if(start>=text.Length || text[waitMarker+1]!='\\' || text[waitMarker+2]!='n' ||
		   !IsProseWrap(text,waitMarker+2,throughWait:true))return false;
		int before=waitMarker-2;
		while(before>=0 && text[before] is ' ' or '^' or '\t')before--;
		while(start<text.Length && text[start] is ' ' or '^' or '\t')start++;
		// Keep punctuation, staged entrances, uppercase starts, and explicit
		// formatting as evidence that the page boundary could be intentional.
		return before>=0 && char.IsAsciiLetterOrDigit(text[before]) &&
		    start<text.Length && char.IsAsciiLetterLower(text[start]);
	}

	private static bool WouldOrphanLastWord(string text,int start,int x,int wordWidth,int width,int size,int spacing)
	{
		bool Separator(char c)=>char.IsWhiteSpace(c) || c=='^';
		int next=start;
		while(next<text.Length && !Separator(text[next]) && text[next] is not ('\\' or '<' or '>' or '|'))next++;
		if(next==start || next==text.Length || !Separator(text[next]))return false;
		while(next<text.Length && Separator(text[next]))next++;
		int end=next;
		while(end<text.Length && !Separator(text[end]) && text[end] is not ('\\' or '<' or '>' or '|'))end++;
		if(end==next || end-next>9)return false;
		int tailEnd=end;
		while(tailEnd<text.Length && Separator(text[tailEnd]))tailEnd++;
		if(tailEnd!=text.Length && !(tailEnd+1<text.Length && text[tailEnd]=='\\' && text[tailEnd+1]=='k'))return false;
		int combined=wordWidth+Wa2EnglishText.Advance(' ',size,spacing)+Wa2EnglishText.WordWidth(text,next,size,spacing);
		return combined<=width && x+wordWidth<=width && x+combined>width;
	}
	private static int PageGlyphGroupLength(string text,int index)
	{
		const string opening = "（［｛〈《「『【〔(";
		const string closing = "、。，．！？：；）］｝〉》」』】〕々ー…‥ぁぃぅぇぉっゃゅょゎァィゥェォッャュョヮ";
		int Next(int from)
		{
			int next=from+1;
			if(next+1<text.Length && text[next]=='\\' && text[next+1]=='n' && IsProseWrap(text,next+1))
				next+=2;
			return next;
		}
		int count=1, end=Next(index);
		if (end<text.Length && opening.Contains(text[index]) && text[end] is not ('\\' or '<' or '>' or '\r' or '\n'))
		{
			count++;
			end=Next(end);
		}
		while (end<text.Length && closing.Contains(text[end]))
		{
			count++;
			end=Next(end);
		}
		return count;
	}
	public int ParseDecimalDigits(string input, ref int index)
	{
		int result = 0;

		while (index < input.Length && char.IsDigit(input[index]))
		{
			result = result * 10 + (input[index] - '0');
			index++;
		}
		if (index >= input.Length || input[index] != ':')
			index = Math.Max(0, index - 1);

		return result;
	}
	public void DrawChar(CharRenderData r, bool shadowPass)
	{
		if (!Wa2Def.FontMap.TryGetValue(r.Chr, out int pos))
		{
			if (!shadowPass && ReportedMissing.Add(r.Chr))
			{
				GD.Print($"未知字符 '{r.Chr}'");
			}
			return;
		}
		if (pos >= 0)
		{
			int x = pos % 80;
			int y = pos / 80;
			if (EnglishLayout)
			{
				// The patch's glyphs occupy a 32px design area inside 40px
				// cells. Retain the entire cell, including g/j/y/comma tails.
				float scale = r.Size / 32f;
				var target = new Rect2(r.X - 4 * scale, r.Y - 4 * scale, Rect1Size * scale, Rect1Size * scale);
				var source = new Rect2(x * Rect1Size, y * Rect1Size, Rect1Size, Rect1Size);
				var tint = shadowPass ? ShadowColor : Color;
				tint.A *= r.Alpha;
				DrawTextureRectRegion(shadowPass ? ShadowTexture : FontTexture, target, source, tint);
				return;
			}
			if (shadowPass)
			{
				Rect2 rect2 = new(new Vector2(r.X - r.Size / 28f * 2, r.Y - r.Size / 28f * 2), new Vector2(r.Size / 28f * 32, r.Size / 28f * 32));
				Rect2 shadowRect = new(new Vector2(x, y) * Rect1Size + new Vector2(2, 2), new Vector2(32, 32));
				DrawTextureRectRegion(ShadowTexture, rect2, shadowRect, new Color(0.15f, 0.15f, 0.15f, r.Alpha));
			}
			else
			{
				Rect2 rect = new(new Vector2(r.X, r.Y), new Vector2(r.Size, r.Size));
				Rect2 srcRect = new(new Vector2(x, y) * Rect1Size + new Vector2(4, 4), new Vector2(28, 28));
				DrawTextureRectRegion(FontTexture, rect, srcRect, new Color(Color.R, Color.G, Color.B, r.Alpha));
			}
		}
	}
	public TextParseResult SetText(string text, int progress = -1)
	{
		Text = text;
		return Update(progress);
	}
	// A presentation mirror may reflow the current glyphs without advancing the
	// VM, changing its segment, or independently guessing its reveal progress.
	internal int PresentationSegment => _memoValid && ReferenceEquals(_memoText,Text) ? _memoSegment : Segment;
	internal int PresentationProgress => _memoValid && ReferenceEquals(_memoText,Text) ? _memoProgress : 0;
	public TextParseResult MirrorPresentation(Wa2Label source)
	{
		CopyPresentationStyle(source);
		Segment=source.PresentationSegment;
		return SetText(source.Text,source.PresentationProgress);
	}
	public void CopyPresentationStyle(Wa2Label source)
	{
		FontTexture=source.FontTexture; ShadowTexture=source.ShadowTexture;
		Rect1Size=source.Rect1Size; Color=source.Color; Shadow=source.Shadow;
		ShadowColor=source.ShadowColor;
	}
#if DEBUG
	public Godot.Collections.Dictionary InspectLayout(string text, int progress, int segment)
	{
		Segment = segment;
		var result = SetText(text, progress);
		var glyphs = new Godot.Collections.Array<Godot.Collections.Dictionary>();
		foreach (var glyph in _renderDatas)
			glyphs.Add(new Godot.Collections.Dictionary { ["character"] = glyph.Chr.ToString(), ["x"] = glyph.X,
				["y"] = glyph.Y, ["size"] = glyph.Size, ["alpha"] = glyph.Alpha });
		return new Godot.Collections.Dictionary { ["glyphs"] = glyphs, ["end"] = result.EndPosition,
			["complete"] = result.ParseEnd, ["wait"] = result.WaitKey, ["bounds"] = TextBounds };
	}
#endif
}
